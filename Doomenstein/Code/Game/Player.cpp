#include "Game/Player.hpp"
#include "Game/Game.hpp"
#include "Game/Map.hpp"
#include "Game/MusicManager.hpp"
#include "Game/Actor.hpp"
#include "Game/App.hpp"
#include "Game/SinistarController.hpp"
#include "Engine/Core/DebugRender.hpp"
#include "Engine/Renderer/Camera.hpp"
#include "Engine/Math/Mat44.hpp"
#include "Engine/Input/InputSystem.hpp"
#include "Engine/Core/Clock.hpp"
#include "Engine/Core/EngineCommon.hpp"
#include "Engine/Core/VertexUtils.hpp"
#include "Engine/Renderer/Texture.hpp"
#include "Engine/Math/SplineUtils.hpp"
#include "Engine/Renderer/SpriteSheet.hpp"
#include "Engine/Core/Timer.hpp"

Player::Player(Game* theGame, Map* theMap)
		:Controller(theMap)
{
	m_position = Vec3(0, 0, 0);
	m_velocity = Vec3(0, 0, 0);

	m_playerCam = new Camera();
	m_playerUICam = new Camera();

	m_playerUICam->SetOrthoView(Vec2(0.f, 0.f), Vec2(1600.f, 800.f));


	m_playerCam->SetPosition(m_position);

	m_playerCam->SetCameraToRenderTransform(Mat44(Vec4(0.f, 0.f, 1.f, 0.f), Vec4(-1.f, 0.f, 0.f, 0.f), Vec4(0.f, 1.f, 0.f, 0.f), Vec4(0.f, 0.f, 0.f, 1.f)));

	XmlDocument playerConfigDoc;
	playerConfigDoc.LoadFile("Data/XML/PlayerConfig.xml");

	Texture* butlerTexture = g_engine->m_renderer->CreateOrGetTextureFromFile("Data/Images/ButlerHeadbang.png");
	m_butlerSheet = new SpriteSheet(*butlerTexture, IntVec2(2, 1));

	m_rageConfig.PopulateFromXmlDocument(*playerConfigDoc.FirstChildElement());


	m_game = theGame;
}

Player::~Player()
{
	delete m_playerCam;
	m_playerCam = nullptr;
}

void Player::Update(float deltaSeconds)
{
	
	if (m_isAccelerating)
	{
		m_position += m_velocity * deltaSeconds * m_moveSpeed;
	}

	if (m_gloryKillTimer != nullptr)
	{
		if (m_gloryKillTimer->HasPeriodElapsed())
		{
			m_gloryKillTimer->Stop();
			delete m_gloryKillTimer;
			m_gloryKillTimer = nullptr;
		}
	}

	if (m_uiBeatTimer != nullptr)
	{
		if (m_uiBeatTimer->HasPeriodElapsed())
		{
			delete m_uiBeatTimer;
			m_uiBeatTimer = nullptr;
		}
	}

	if (m_rageTimer != nullptr && m_rageState == RageStates::RAGE_STARTUP)
	{
		if (m_rageTimer->HasPeriodElapsed())
		{
			QueueActionForBeat("Rage");
			m_rageState = RageStates::WAITING_FOR_RAGE;
			
		}
		m_trauma = SmoothStart4((float)m_rageTimer->GetElapsedFraction());
	}

	float beatFraction = g_musicManager->GetFractionToNextBeat();
	if (beatFraction > g_gameConfigBlackboard.GetValue("beatEarlyThreshold", -1.f) || beatFraction < g_gameConfigBlackboard.GetValue("beatLateThreshold", -1.f))
	{
		activeButlerIndex = 1;
	}
	else
	{
		activeButlerIndex = 0;
	}

	if (m_rageTimer != nullptr && m_rageState == RageStates::WAITING_FOR_RAGE)
	{
		m_trauma = 1.f;
	}
	if (m_rageState == RageStates::RAGING)
	{
		m_rageAccrued -= m_rageConfig.GetValue("rageDecayPerSecond", 0.f) * (float)m_game->m_gameClock->GetDeltaSeconds();

		if (m_rageAccrued <= 0.f)
		{
			m_rageAccrued = 0.f;
			m_rageState = RageStates::NORMAL;
			m_rageTimer->Stop();
			delete m_rageTimer;
			m_rageTimer = nullptr;

			m_rageTimer = new Timer(0.75, m_game->m_gameClock);
			m_rageTimer->Start();
			GetActor()->EquipWeapon(WeaponDefinition::s_weaponDefs[(int)WeaponTypes::PISTOL]);
		}
	}
	
	m_playerCam->SetPosition(m_position);
	m_playerCam->SetOrientation(m_orientation);
	if (m_possessedHandle == ActorHandle::INVALID)
	{
		UpdateInput(deltaSeconds);
	}
	else
	{
		m_position = GetActor()->m_position + Vec3(0.f, 0.f, GetActor()->m_eyeHeight);
		m_orientation.m_yawDegrees = GetActor()->m_orientation.m_yawDegrees;
		if (GetActor()->m_isDead)
		{

			GetActor()->m_eyeHeight -= deltaSeconds * .25f;
			GetActor()->m_eyeHeight = GetClamped(GetActor()->m_eyeHeight, GetActor()->m_position.z + .1f, GetActor()->m_definition.m_cameraData.m_eyeHeight);
		}
		else
		{
			if (!GetActor()->m_isPerformingGlorykill && m_gloryKillTimer == nullptr)
			{
				if (m_controllerIndex == -1)
				{
					UpdateActor(deltaSeconds);
				}
				else
				{
					UpdateController(deltaSeconds);
				}
			}
		}
		
	}

	
}

void Player::Render() const
{
	g_engine->m_renderer->BeginCamera(*m_playerUICam);

	if (m_possessedHandle != ActorHandle::INVALID)
	{
		std::vector<Vertex> uiVerts;
		std::vector<Vertex> reticleVerts;
		std::vector<Vertex> gunVerts;

		Actor* actor = GetActor();

		if (actor->m_definition.m_name == "Marine")
		{
			AABB2 UVs;
			if (!actor->m_isPerformingGlorykill && m_gloryKillTimer == nullptr)
			{
				Texture* textureToBind = g_engine->m_renderer->CreateOrGetTextureFromFile(GetActor()->m_currentWeapon.m_weaponDef.m_hudData.m_weaponTexture.c_str());
				AABB2 gunBounds;
				if (GetActor()->m_currentWeapon.m_weaponDef.m_name != "RageMelee")
				{
					gunBounds.m_mins = Vec2(700.f, m_playerUICam->GetOrthoBottomLeft().y + 100.f);
					gunBounds.m_maxs = Vec2(900.f, m_playerUICam->GetOrthoBottomLeft().y + 300.f);
					if (actor->m_currentWeapon.fireCoolDown == actor->m_currentWeapon.m_weaponDef.m_refireTime)
					{
						UVs = actor->m_currentWeapon.m_weaponDef.m_hudData.m_animationGroups[0].m_animations[0]->GetSpriteDefAtTime(0.f).GetUVs();
					}
					else
					{
						float timeElapsed = actor->m_currentWeapon.m_weaponDef.m_refireTime - actor->m_currentWeapon.fireCoolDown;

						UVs = actor->m_currentWeapon.m_weaponDef.m_hudData.m_animationGroups[1].m_animations[0]->GetSpriteDefAtTime(timeElapsed).GetUVs();
						
					}
					
				}
				else
				{
					gunBounds.m_mins = Vec2(300.f, m_playerUICam->GetOrthoBottomLeft().y + 100.f);
					gunBounds.m_maxs = Vec2(1300.f, m_playerUICam->GetOrthoBottomLeft().y + 300.f);
					
					if (actor->m_currentWeapon.fireCoolDown == actor->m_currentWeapon.m_weaponDef.m_refireTime)
					{
						UVs = actor->m_currentWeapon.m_weaponDef.m_hudData.m_animationGroups[0].m_animations[0]->GetSpriteDefAtTime(0.f).GetUVs();
					}
					else
					{
						float timeElapsed = actor->m_currentWeapon.m_weaponDef.m_refireTime - actor->m_currentWeapon.fireCoolDown;

						gunBounds.m_maxs = Vec2(1200.f, m_playerUICam->GetOrthoBottomLeft().y + 300.f);
						UVs = actor->m_currentWeapon.m_weaponDef.m_hudData.m_animationGroups[attackIndex].m_animations[0]->GetSpriteDefAtTime(timeElapsed).GetUVs();
						if (attackIndex == 1)
						{
							textureToBind = g_engine->m_renderer->CreateOrGetTextureFromFile("Data/Images/PunchAnimLeft.png");
						}
						if (attackIndex == 2)
						{
							textureToBind = g_engine->m_renderer->CreateOrGetTextureFromFile("Data/Images/PunchAnimRight.png");
						}
						
					}
				}
				
				AddVertsForAABB2(gunVerts, gunBounds.m_mins, gunBounds.m_maxs, Rgba8::White(255), UVs);
				g_engine->m_renderer->BindTexture(textureToBind);
				g_engine->m_renderer->DrawVertexArray((int)gunVerts.size(), gunVerts.data());
			}
			else
			{
				if (m_gloryKillTimer == nullptr)
				{
					UVs = actor->m_currentWeapon.m_weaponDef.m_hudData.m_animationGroups[2].m_animations[0]->GetSpriteDefAtTime(0.f).GetUVs();
					AddVertsForAABB2(gunVerts, Vec2(300.f, m_playerUICam->GetOrthoBottomLeft().y + 100.f), Vec2(1300.f, m_playerUICam->GetOrthoBottomLeft().y + 300.f), Rgba8::White(255), UVs);
					g_engine->m_renderer->BindTexture(g_engine->m_renderer->CreateOrGetTextureFromFile("Data/Images/PullApart.png"));
					g_engine->m_renderer->DrawVertexArray((int)gunVerts.size(), gunVerts.data());
				}
				else
				{
					if (actor->m_currentWeapon.m_weaponDef.m_name != "RageMelee")
					{
						UVs = actor->m_currentWeapon.m_weaponDef.m_hudData.m_animationGroups[3].m_animations[0]->GetSpriteDefAtTime((float)m_gloryKillTimer->GetElapsedTime()).GetUVs();
						AddVertsForAABB2(gunVerts, Vec2(300.f, m_playerUICam->GetOrthoBottomLeft().y + 100.f), Vec2(1300.f, m_playerUICam->GetOrthoBottomLeft().y + 300.f), Rgba8::White(255), UVs);
						g_engine->m_renderer->BindTexture(g_engine->m_renderer->CreateOrGetTextureFromFile("Data/Images/PullApart.png"));
						g_engine->m_renderer->DrawVertexArray((int)gunVerts.size(), gunVerts.data());
					}
					else
					{
						UVs = actor->m_currentWeapon.m_weaponDef.m_hudData.m_animationGroups[4].m_animations[0]->GetSpriteDefAtTime((float)m_gloryKillTimer->GetElapsedTime()).GetUVs();
						AddVertsForAABB2(gunVerts, Vec2(300.f, m_playerUICam->GetOrthoBottomLeft().y + 100.f), Vec2(1300.f, m_playerUICam->GetOrthoBottomLeft().y + 300.f), Rgba8::White(255), UVs);
						g_engine->m_renderer->BindTexture(g_engine->m_renderer->CreateOrGetTextureFromFile("Data/Images/PullApart.png"));
						g_engine->m_renderer->DrawVertexArray((int)gunVerts.size(), gunVerts.data());
					}
				}
			}
			
			
			AABB2 camViewport = m_playerUICam->GetCameraViewport();
			AABB2 camOrtho = AABB2(m_playerUICam->GetOrthoBottomLeft(), m_playerUICam->GetOrthoTopRight());

			
			std::vector<Vertex> rageVerts;
			if (m_rageState != RageStates::NORMAL)
			{
				Rgba8 rageColor = Rgba8::Red(255);
				if (m_rageState == RageStates::RAGE_STARTUP)
				{
					rageColor = Interpolate(Rgba8::Red(0), Rgba8::Red(80), (float)m_rageTimer->GetElapsedFraction());
				}
				if (m_rageState == RageStates::WAITING_FOR_RAGE || m_rageState == RageStates::RAGING)
				{
					float rageFraction = m_rageAccrued / m_rageConfig.GetValue("rageThreshold", 0.f);

					rageColor = Interpolate(Rgba8::Red(0), Rgba8::Red(80), rageFraction);
				}
				AddVertsForAABB2(rageVerts, Vec2(0.f, 0.f), Vec2(1600.f, 800.f), rageColor, AABB2::ZERO_TO_ONE);
				g_engine->m_renderer->SetBlendMode(BlendMode::ALPHA);
				g_engine->m_renderer->BindTexture(nullptr);
				g_engine->m_renderer->DrawVertexArray((int)rageVerts.size(), rageVerts.data());
			}
			
			

		
			AddVertsForAABB2(uiVerts, Vec2(0.f, 0.f), Vec2(1600.f, 100.f), Rgba8::White(255), AABB2::ZERO_TO_ONE);
			AddVertsForAABB2(reticleVerts, Vec2(767.f, 385.f), Vec2(817.f, 435.f), Rgba8::White(255), AABB2::ZERO_TO_ONE);
			
			std::vector<Vertex> textVerts;
			m_game->m_testFont->AddVertsForText2D(textVerts, Vec2(425.f, 32.f), 40.f, std::to_string(GetActor()->m_health), Rgba8::Black(255));
			m_game->m_testFont->AddVertsForText2D(textVerts, Vec2(420.f, 32.f), 40.f, std::to_string(GetActor()->m_health), Rgba8::White(255));
			if (m_map->dialogueToShow != "")
			{
				Rgba8 color = Rgba8::White(255);
				if (m_map->dialogueToShow == "...COWARD")
				{
					color = Rgba8::Red(255);
				}
				m_game->m_testFont->AddVertsForTextInBox2D(textVerts, m_map->dialogueToShow, AABB2(400.f,500.f, 1200.f, 600.f), 40.f, color, 1.f, Vec2(0.5f, 0.5f), TextBoxMode::SHRINK_TO_FIT);
			}

			float scoreCellHeight = 40.f;
			float scoreMinY = 750.f;
			if (m_uiBeatTimer != nullptr)
			{
				
				
				if (m_gloryKillTimer == nullptr)
				{
					if (shotResult == ShotResult::GOOD_HIT || shotResult == ShotResult::GOOD_MISS)
					{
						float alpha = 1.f - (float)m_uiBeatTimer->GetElapsedFraction();
						Rgba8 color = Rgba8::Green(DenormalizeByte(alpha));
						m_game->m_testFont->AddVertsForTextInBox2D(textVerts, "Good!", AABB2(750.f, 300.f, 850.f, 350.f), 40.f, color, 1.f, Vec2(0.5f, 0.5f), TextBoxMode::SHRINK_TO_FIT);
					}
					if (shotResult == ShotResult::PERFECT_HIT || shotResult == ShotResult::PERFECT_MISS)
					{
						float alpha = 1.f - (float)m_uiBeatTimer->GetElapsedFraction();
						Rgba8 color = Rgba8::Cyan(DenormalizeByte(alpha));
						m_game->m_testFont->AddVertsForTextInBox2D(textVerts, "Perfect!", AABB2(750.f, 300.f, 850.f, 350.f), 40.f, color, 1.f, Vec2(0.5f, 0.5f), TextBoxMode::SHRINK_TO_FIT);
					}
				}



				if (shotResult == ShotResult::GOOD_HIT || shotResult == ShotResult::PERFECT_HIT)
				{
					scoreCellHeight = Interpolate(40.f, 80.f, 1.f - (float)m_uiBeatTimer->GetElapsedFraction());
					scoreMinY = Interpolate(760.f, 710.f, 1.f - (float)m_uiBeatTimer->GetElapsedFraction());
				}
				
			}

			
			m_game->m_testFont->AddVertsForText2D(textVerts, Vec2(30.f, scoreMinY), scoreCellHeight, std::to_string(score), Rgba8::White(255));
			
			

			g_engine->m_renderer->BindTexture(g_engine->m_renderer->CreateOrGetTextureFromFile(GetActor()->m_currentWeapon.m_weaponDef.m_hudData.m_hudTexture.c_str()));
			g_engine->m_renderer->DrawVertexArray((int)uiVerts.size(), uiVerts.data());

			Texture* reticleTexture = g_engine->m_renderer->CreateOrGetTextureFromFile(GetActor()->m_currentWeapon.m_weaponDef.m_hudData.m_reticleTexture.c_str());
			g_engine->m_renderer->BindTexture(reticleTexture);
			g_engine->m_renderer->DrawVertexArray((int)reticleVerts.size(), reticleVerts.data());

			g_engine->m_renderer->BindTexture(&m_game->m_testFont->GetTexture());
			g_engine->m_renderer->SetBlendMode(BlendMode::ALPHA);
			g_engine->m_renderer->DrawVertexArray((int)textVerts.size(), textVerts.data());

			std::vector<Vertex> rageBarVerts;
			Rgba8 rageBarColor = Rgba8::Orange(255);
			if (m_rageAccrued >= m_rageConfig.GetValue("rageThreshold", 0.f))
			{
				rageBarColor = Interpolate(Rgba8::Orange(255), Rgba8::Red(255), SmoothStart2(g_musicManager->GetFractionToNextBeat()));
			}
			if (m_rageState == RageStates::RAGING)
			{
				rageBarColor = Rgba8::Red(255);
			}
			float rageFraction = m_rageAccrued / m_rageConfig.GetValue("rageThreshold", -1.f);
			float maxX = RangeMap(rageFraction, 0.f, 1.f, 50.f, 170.f);
			AddVertsForAABB2(rageBarVerts, Vec2(50.f, 40.f), Vec2(maxX, 85.f), rageBarColor, AABB2::ZERO_TO_ONE);
			g_engine->m_renderer->BindTexture(nullptr);
			g_engine->m_renderer->DrawVertexArray((int)rageBarVerts.size(), rageBarVerts.data());

			std::vector<Vertex> butlerVerts;
			AABB2 butlerUVs = m_butlerSheet->GetSpriteDef(activeButlerIndex).GetUVs();
			AddVertsForAABB2(butlerVerts, Vec2(750.f, 10.f), Vec2(850.f, 90.f), Rgba8::White(255), butlerUVs);
			g_engine->m_renderer->BindTexture(&m_butlerSheet->GetTexture());
			g_engine->m_renderer->DrawVertexArray((int)butlerVerts.size(), butlerVerts.data());

			Rgba8 helperColor = Rgba8::Black(255);
			std::vector<Vertex> beatVerts;
			float fractionToNextBeat = g_musicManager->GetFractionToNextBeat() + .05f;

			if (fractionToNextBeat > g_gameConfigBlackboard.GetValue("beatEarlyThreshold", -1.f) || fractionToNextBeat < g_gameConfigBlackboard.GetValue("beatLateThreshold", -1.f) - .1f)
			{
				float interpFraction = RangeMap(fractionToNextBeat, .75f, 1.05f, 0.f, 1.f);
				helperColor = Interpolate(Rgba8::Black(255), Rgba8::White(255), interpFraction);
			}

			AddVertsForAABB2(beatVerts, Vec2(583.f, 350.f), Vec2(633.f, 450.f), helperColor, AABB2::ZERO_TO_ONE);
			Texture* textureForBeats = g_engine->m_renderer->CreateOrGetTextureFromFile("Data/Images/BeatHelperLeft.png");
			g_engine->m_renderer->BindTexture(textureForBeats);
			g_engine->m_renderer->DrawVertexArray((int)beatVerts.size(), beatVerts.data());
			beatVerts.clear();
			AddVertsForAABB2(beatVerts, Vec2(967.f, 350.f), Vec2(1017.f, 450.f), helperColor, AABB2::ZERO_TO_ONE);
			textureForBeats = g_engine->m_renderer->CreateOrGetTextureFromFile("Data/Images/BeatHelperRight.png");
			g_engine->m_renderer->BindTexture(textureForBeats);
			g_engine->m_renderer->DrawVertexArray((int)beatVerts.size(), beatVerts.data());
			beatVerts.clear();

			float beatIndicatorLeftXMin = ComputeCubicBezier1D(183.f, 316.3f, 449.6f, 583.f, fractionToNextBeat);
			float beatIndicatorRightXMin = ComputeCubicBezier1D(1367.f, 1233.7f, 1100.4f, 967.f, fractionToNextBeat);
			float indicatorAlpha = 255.f;

			if (fractionToNextBeat >= .9f)
			{
				indicatorAlpha = RangeMapClamped(fractionToNextBeat, .9f, 1.05f, 255.f, 0.f);
			}
			else
			{
				indicatorAlpha = RangeMapClamped(fractionToNextBeat, 0.f, 9.f, 127.f, 255.f);
			}

			AddVertsForAABB2(beatVerts, Vec2(beatIndicatorLeftXMin, 350.f), Vec2(beatIndicatorLeftXMin + 50.f, 450.f), Rgba8::White((unsigned char)indicatorAlpha), AABB2::ZERO_TO_ONE);
			textureForBeats = g_engine->m_renderer->CreateOrGetTextureFromFile("Data/Images/BeatIndicatorLeft.png");
			g_engine->m_renderer->BindTexture(textureForBeats);
			g_engine->m_renderer->SetBlendMode(BlendMode::ALPHA);
			g_engine->m_renderer->DrawVertexArray((int)beatVerts.size(), beatVerts.data());
			beatVerts.clear();

			AddVertsForAABB2(beatVerts, Vec2(beatIndicatorRightXMin, 350.f), Vec2(beatIndicatorRightXMin + 50.f, 450.f), Rgba8::White((unsigned char)indicatorAlpha), AABB2::ZERO_TO_ONE);
			textureForBeats = g_engine->m_renderer->CreateOrGetTextureFromFile("Data/Images/BeatIndicatorRight.png");
			g_engine->m_renderer->BindTexture(textureForBeats);
			g_engine->m_renderer->DrawVertexArray((int)beatVerts.size(), beatVerts.data());
			beatVerts.clear();

			fractionToNextBeat -= 1.f;
			beatIndicatorLeftXMin = ComputeCubicBezier1D(183.f, 316.3f, 449.6f, 583.f, fractionToNextBeat);
			beatIndicatorRightXMin = ComputeCubicBezier1D(1367.f, 1233.7f, 1100.4f, 967.f, fractionToNextBeat);

			indicatorAlpha = RangeMapClamped(fractionToNextBeat, -1.f, 0.f, 0.f, 127.f);

			AddVertsForAABB2(beatVerts, Vec2(beatIndicatorLeftXMin, 350.f), Vec2(beatIndicatorLeftXMin + 50.f, 450.f), Rgba8::White((unsigned char)indicatorAlpha), AABB2::ZERO_TO_ONE);
			textureForBeats = g_engine->m_renderer->CreateOrGetTextureFromFile("Data/Images/BeatIndicatorLeft.png");
			g_engine->m_renderer->BindTexture(textureForBeats);
			g_engine->m_renderer->DrawVertexArray((int)beatVerts.size(), beatVerts.data());
			beatVerts.clear();

			AddVertsForAABB2(beatVerts, Vec2(beatIndicatorRightXMin, 350.f), Vec2(beatIndicatorRightXMin + 50.f, 450.f), Rgba8::White((unsigned char)indicatorAlpha), AABB2::ZERO_TO_ONE);
			textureForBeats = g_engine->m_renderer->CreateOrGetTextureFromFile("Data/Images/BeatIndicatorRight.png");
			g_engine->m_renderer->BindTexture(textureForBeats);
			g_engine->m_renderer->DrawVertexArray((int)beatVerts.size(), beatVerts.data());
			beatVerts.clear();

			if (actor->m_isDead)
			{

				uiVerts.clear();
				AddVertsForAABB2(uiVerts, m_map->m_game->m_uiCamera->GetOrthoBottomLeft(), m_map->m_game->m_uiCamera->GetOrthoTopRight(), Rgba8::Black(100), AABB2::ZERO_TO_ONE);
				g_engine->m_renderer->BindTexture(nullptr);
				g_engine->m_renderer->SetBlendMode(BlendMode::ALPHA);
				g_engine->m_renderer->DrawVertexArray((int)uiVerts.size(), uiVerts.data());
			}
		}
		
	}
	
}

void Player::UpdateInput(float deltaSeconds)
{
	Mat44 playerOrientation = m_orientation.GetAsMatrix_IFwd_JLeft_KUp();

	XboxController const& controller = g_engine->m_inputSystem->GetController(0);

	Vec3 iBasis = playerOrientation.GetIBasis3D();
	Vec3 jBasis = playerOrientation.GetJBasis3D();
	Vec3 worldZVel = Vec3(0.f, 0.f, 0.f);

	
	if (g_engine->m_inputSystem->IsKeyDown('W') || controller.GetLeftStick().GetPosition().y != 0)
	{
		m_isAccelerating = true;
		if (controller.IsConnected() && controller.GetLeftStick().GetPosition().y != 0)
		{
			iBasis *= controller.GetLeftStick().GetPosition().y;
		}
		iBasis *= 1.f;
	}

	if (g_engine->m_inputSystem->IsKeyDown('S'))
	{
		iBasis *= -1.f;
		m_isAccelerating = true;
	}

	if (g_engine->m_inputSystem->IsKeyDown('A') || controller.GetLeftStick().GetPosition().x != 0)
	{
		if (controller.IsConnected() && controller.GetLeftStick().GetPosition().x != 0)
		{
			jBasis *= -controller.GetLeftStick().GetPosition().x;
		}

		jBasis *= 1.f;
		m_isAccelerating = true;
	}

	if (g_engine->m_inputSystem->IsKeyDown('D'))
	{

		jBasis *= -1.f;
		m_isAccelerating = true;
	}

	if (!g_engine->m_inputSystem->IsKeyDown('W') && !g_engine->m_inputSystem->IsKeyDown('S') && controller.GetLeftStick().GetPosition().y == 0)
	{
		iBasis *= 0;
	}

	if (!g_engine->m_inputSystem->IsKeyDown('A') && !g_engine->m_inputSystem->IsKeyDown('D') && controller.GetLeftStick().GetPosition().x == 0)
	{
		jBasis *= 0;
	}

	if (g_engine->m_inputSystem->IsKeyDown('Z') || controller.IsButtonDown(XboxButtonID::LEFT_BUMPER))
	{
		worldZVel = Vec3(0, 0, 1);
		m_isAccelerating = true;
	}

	if (g_engine->m_inputSystem->IsKeyDown('C') || controller.IsButtonDown(XboxButtonID::RIGHT_BUMPER))
	{
		worldZVel += Vec3(0, 0, -1);
		m_isAccelerating = true;
	}

	if (!g_engine->m_inputSystem->IsKeyDown('W') && !g_engine->m_inputSystem->IsKeyDown('S') && !g_engine->m_inputSystem->IsKeyDown('A') && !g_engine->m_inputSystem->IsKeyDown('D') && !g_engine->m_inputSystem->IsKeyDown('Z') && !g_engine->m_inputSystem->IsKeyDown('C') 
		&& controller.GetLeftStick().GetMagnitude() == 0.f && !controller.IsButtonDown(XboxButtonID::LEFT_BUMPER) && !controller.IsButtonDown(XboxButtonID::RIGHT_BUMPER))
	{
		iBasis *= 0;
		jBasis *= 0;
		m_isAccelerating = false;

	}

	if (!g_engine->m_inputSystem->IsKeyDown('Q') && !g_engine->m_inputSystem->IsKeyDown('E'))
	{
		m_angularVelocity.m_rollDegrees = 0.f;
	}

	if (g_engine->m_inputSystem->WasKeyJustPressed(KEYCODE_SHIFT) || controller.WasButtonJustPressed(XboxButtonID::A))
	{
		m_moveSpeed *= 15.f;
	}

	if (g_engine->m_inputSystem->WasKeyJustReleased(KEYCODE_SHIFT) || controller.WasButtonJustReleased(XboxButtonID::A))
	{
		m_moveSpeed *= .0666666f;
	}

	if (g_engine->m_inputSystem->WasKeyJustPressed('H') || controller.WasButtonJustPressed(XboxButtonID::START))
	{
		m_position = Vec3(0.f, 0.f, 0.f);
		m_orientation.m_pitchDegrees = 0.f;
		m_orientation.m_yawDegrees = 0.f;
		m_orientation.m_rollDegrees = 0.f;
	}

	if (g_engine->m_inputSystem->WasKeyJustPressed('P'))
	{
		if (m_game->m_gameClock->IsPaused())
		{
			m_game->m_gameClock->Unpause();
		}
		else
		{
			m_game->m_gameClock->Pause();
		}
		
	}

	if (g_engine->m_inputSystem->WasKeyJustPressed('O'))
	{
		m_game->m_gameClock->StepSingleFrame();
	}

	if (g_engine->m_inputSystem->IsKeyDown('T'))
	{
		m_game->m_gameClock->SetTimeScale(.1f);
	}

	if (g_engine->m_inputSystem->WasKeyJustReleased('T'))
	{
		m_game->m_gameClock->SetTimeScale(1.f);
	}




	m_velocity = iBasis + jBasis + worldZVel;

	if (controller.GetRightStick().GetMagnitude() == 0)
	{
		Vec2 cursorDelta = g_engine->m_inputSystem->GetCursorClientDelta();

		m_orientation.m_yawDegrees -= cursorDelta.x * 0.125f;
		m_orientation.m_pitchDegrees += cursorDelta.y * 0.125f;
		m_orientation.m_pitchDegrees = GetClamped(m_orientation.m_pitchDegrees, -85.f, 85.f);
	}
	else
	{
		m_orientation.m_yawDegrees -= controller.GetRightStick().GetPosition().x;
		m_orientation.m_pitchDegrees -= controller.GetRightStick().GetPosition().y;
	}

	if (g_engine->m_inputSystem->IsKeyDown('Q') || controller.GetLeftTrigger() > 0.f)
	{
		if (controller.GetLeftTrigger() > 0.f)
		{
			float rangeMappedTriggerInput = RangeMap(controller.GetLeftTrigger(), 0.f, 255.f, 0.f, 1.f);
			m_orientation.m_rollDegrees -= m_rollSpeed * deltaSeconds * rangeMappedTriggerInput;
		}
		else
		{
			m_orientation.m_rollDegrees -= m_rollSpeed * deltaSeconds;
		}
		
	}

	if (g_engine->m_inputSystem->IsKeyDown('E') || controller.GetRightTrigger() > 0.f)
	{
		if (controller.GetRightTrigger() > 0.f)
		{
			float rangeMappedTriggerInput = RangeMap(controller.GetRightTrigger(), 0.f, 255.f, 0.f, 1.f);
			m_orientation.m_rollDegrees += m_rollSpeed * deltaSeconds * rangeMappedTriggerInput;
		}
		else
		{
			m_orientation.m_rollDegrees += m_rollSpeed * deltaSeconds;
		}
		
	}

	if (g_engine->m_inputSystem->WasKeyJustPressed(KEYCODE_LMB))
	{
		RaycastResult3D tempActorResult;
		RaycastResult3D tempWorldResult;
		tempWorldResult = m_game->m_currentMap->RaycastVsTile3D(m_position, m_orientation.GetForwardDir_IFwd_JLeft_KUp(), 10.f);
		tempActorResult = m_game->m_currentMap->RaycastVsActors(m_position, m_orientation.GetForwardDir_IFwd_JLeft_KUp(), 10.f, nullptr);
		if (tempWorldResult.m_didImpact && tempActorResult.m_didImpact)
		{
			if (tempWorldResult.m_impactDist < tempActorResult.m_impactDist)
			{
				m_raycastResult = tempWorldResult;
			}
			else
			{
				m_raycastResult = tempActorResult;
			}
		}
		else if(tempWorldResult.m_didImpact && !tempActorResult.m_didImpact)
		{
			m_raycastResult = tempWorldResult;
		}
		else
		{
			m_raycastResult = tempActorResult;
		}

		DebugAddWorldArrow(m_raycastResult.m_rayStartPoint, m_raycastResult.m_rayStartPoint + (m_raycastResult.m_rayFwdNormal * m_raycastResult.m_rayMaxLength), .01f, 10.f, Rgba8::White(255), Rgba8::White(255), DebugRenderMode::X_RAY);
		
		if (m_raycastResult.m_didImpact)
		{
			DebugAddWorldArrow(m_raycastResult.m_impactPos, m_raycastResult.m_impactPos + (m_raycastResult.m_impactNormal * (m_raycastResult.m_rayMaxLength * .03f)), .03f, 10.f, Rgba8::Blue(255), Rgba8::Blue(255));
			DebugAddWorldSphere(m_raycastResult.m_impactPos, .06f, 10.f);
		}
	}
	if (g_engine->m_inputSystem->WasKeyJustPressed(KEYCODE_RMB))
	{
		RaycastResult3D tempActorResult;
		RaycastResult3D tempWorldResult;
		tempWorldResult = m_game->m_currentMap->RaycastVsTile3D(m_position, m_orientation.GetForwardDir_IFwd_JLeft_KUp(), 0.25f);
		tempActorResult = m_game->m_currentMap->RaycastVsActors(m_position, m_orientation.GetForwardDir_IFwd_JLeft_KUp(), 0.25f, nullptr);
		if (tempWorldResult.m_didImpact && tempActorResult.m_didImpact)
		{
			if (tempWorldResult.m_impactDist < tempActorResult.m_impactDist)
			{
				m_raycastResult = tempWorldResult;
			}
			else
			{
				m_raycastResult = tempActorResult;
			}
		}
		else if (tempWorldResult.m_didImpact && !tempActorResult.m_didImpact)
		{
			m_raycastResult = tempWorldResult;
		}
		else
		{
			m_raycastResult = tempActorResult;
		}

		DebugAddWorldArrow(m_raycastResult.m_rayStartPoint, m_raycastResult.m_rayStartPoint + (m_raycastResult.m_rayFwdNormal * m_raycastResult.m_rayMaxLength), .01f, 10.f, Rgba8::White(255), Rgba8::White(255), DebugRenderMode::X_RAY);

		if (m_raycastResult.m_didImpact)
		{
			DebugAddWorldArrow(m_raycastResult.m_impactPos, m_raycastResult.m_impactPos + (m_raycastResult.m_impactNormal * (m_raycastResult.m_rayMaxLength)), .03f, 10.f, Rgba8::Blue(255), Rgba8::Blue(255));
			DebugAddWorldSphere(m_raycastResult.m_impactPos, .06f, 10.f);
		}
	}

	if (g_engine->m_inputSystem->WasKeyJustPressed('N'))
	{
		m_map->DebugPossessNextActor();
	}
	
	if (g_engine->m_inputSystem->WasKeyJustPressed('F'))
	{
		for (int actorIndex = 0; actorIndex < (int)m_map->m_actors.size(); ++actorIndex)
		{
			if (m_map->m_actors[actorIndex] != nullptr)
			{
				if (m_map->m_actors[actorIndex]->m_definition.m_name == "Marine")
				{
					Possess(m_map->m_actors[actorIndex]->m_handle);
					GetActor()->isPossessedByPlayer = true;
					GetActor()->OnPossessed(this);
				}
			}
		}
		
	}

	m_orientation.m_rollDegrees = GetClamped(m_orientation.m_rollDegrees, -45.f, 45.f);
}

void Player::UpdateActor([[maybe_unused]] float deltaSeconds)
{
	Actor* actorToUpdate = GetActor();
	Mat44 playerOrientation = m_orientation.GetAsMatrix_IFwd_JLeft_KUp();

	XboxController const& controller = g_engine->m_inputSystem->GetController(0);

	Vec2 cursorDelta = g_engine->m_inputSystem->GetCursorClientDelta();
	

	Vec3 playerIBasis = playerOrientation.GetIBasis3D();
	playerIBasis.z = 0.f;
	Vec3 playerJBasis = playerOrientation.GetJBasis3D();
	playerJBasis.z = 0.f;
	
	float speedToUseForMovement = actorToUpdate->m_definition.m_physicsData.m_walkSpeed;
	if (g_engine->m_inputSystem->IsKeyDown(KEYCODE_SHIFT))
	{
		speedToUseForMovement = actorToUpdate->m_definition.m_physicsData.m_runSpeed;
	}

	if (m_rageState == RageStates::RAGING)
	{
		speedToUseForMovement = m_rageConfig.GetValue("rageMoveSpeed", 0.f);
	}

	if (g_engine->m_inputSystem->IsKeyDown('W'))
	{
		actorToUpdate->MoveInDirection(playerIBasis, speedToUseForMovement);
	}
	if (g_engine->m_inputSystem->IsKeyDown('S'))
	{
		actorToUpdate->MoveInDirection(-playerIBasis, speedToUseForMovement);
	}
	if (g_engine->m_inputSystem->IsKeyDown('A'))
	{
		actorToUpdate->MoveInDirection(playerJBasis, speedToUseForMovement);
	}
	if (g_engine->m_inputSystem->IsKeyDown('D'))
	{
		actorToUpdate->MoveInDirection(-playerJBasis, speedToUseForMovement);
	}

	if (g_engine->m_inputSystem->WasKeyJustPressed('J'))
	{
		actorToUpdate->m_health = 0;
	}

	if (g_engine->m_inputSystem->WasKeyJustPressed(KEYCODE_LMB) && !actorToUpdate->m_isPerformingGlorykill)
	{
		//m_map->m_sinistar->CallLightning(GetActor()->m_position + Vec3(5.f, 0.f, 0.f));
		m_shotThisBeat = true;
		if (m_uiBeatTimer == nullptr)
		{
			m_uiBeatTimer = new Timer(.5, m_game->m_gameClock);
			m_uiBeatTimer->Start();
		}
		else
		{
			m_uiBeatTimer->Stop();
			m_uiBeatTimer->Start();
		}

		if (m_rageState != RageStates::RAGING)
		{
		
			shotResult = GetActor()->m_currentWeapon.Fire(m_position, m_orientation.GetForwardDir_IFwd_JLeft_KUp());

			if (shotResult == ShotResult::GOOD_HIT || shotResult == ShotResult::PERFECT_HIT)
			{
				m_trauma += actorToUpdate->m_currentWeapon.m_weaponDef.m_traumaToInduce * actorToUpdate->m_currentWeapon.m_weaponDef.m_perfectModifier;
				m_trauma = GetClamped(m_trauma, 0.f, .75f);

				if (shotResult == ShotResult::GOOD_HIT)
				{
					score += 300;
				}
				if (shotResult == ShotResult::PERFECT_HIT)
				{
					score += 500;
				}
			}
		}

		
	}

	if (g_engine->m_inputSystem->IsKeyDown(KEYCODE_LMB) && m_rageState == RageStates::RAGING && !actorToUpdate->m_isPerformingGlorykill)
	{
		bool waitingOnFire = false;
		m_shotThisBeat = true;
		for (int actionIndex = 0; actionIndex < (int)m_queuedActions.size(); ++actionIndex)
		{
			if (m_queuedActions[actionIndex] == "Fire")
			{
				waitingOnFire = true;
				break;
			}
		}

		if (!waitingOnFire)
		{
			QueueActionForBeat("Fire");
		}
		
	}

	if (controller.GetRightStick().GetMagnitude() == 0)
	{
		Vec2 mouseDelta = g_engine->m_inputSystem->GetCursorClientDelta();

		float yawDegrees = actorToUpdate->m_orientation.m_yawDegrees - mouseDelta.x * 0.125f;
		actorToUpdate->TurnInDirection(yawDegrees, actorToUpdate->m_definition.m_physicsData.m_turnSpeed);

		m_orientation.m_pitchDegrees += mouseDelta.y * 0.125f;
		m_orientation.m_pitchDegrees = GetClamped(m_orientation.m_pitchDegrees, -85.f, 85.f);

	}

	if (g_engine->m_inputSystem->WasKeyJustPressed('N'))
	{
		m_map->DebugPossessNextActor();
	}

	if (g_engine->m_inputSystem->WasKeyJustPressed('P'))
	{
		if (m_game->m_gameClock->IsPaused())
		{
			m_game->m_gameClock->Unpause();
		}
		else
		{
			m_game->m_gameClock->Pause();
		}

	}

	if (g_engine->m_inputSystem->WasKeyJustPressed('O'))
	{
		m_game->m_gameClock->StepSingleFrame();
	}

	if (g_engine->m_inputSystem->WasKeyJustPressed('E'))
	{
		RaycastResult3D glorykillRaycast = m_map->RaycastVsActors(m_position, m_orientation.GetForwardDir_IFwd_JLeft_KUp().GetNormalized(), 2.f, GetActor());

		if (glorykillRaycast.m_didImpact && !GetActor()->m_isPerformingGlorykill)
		{
			for (int actorIndex = 0; actorIndex < (int)m_map->m_actors.size(); ++actorIndex)
			{
				Actor* actor = m_map->m_actors[actorIndex];
				if (actor != nullptr)
				{
					if (actor->m_stun <= 0 && !actor->m_isDead)
					{
						if (IsPointInsideCylinder(glorykillRaycast.m_impactPos + (glorykillRaycast.m_rayFwdNormal * .1f), actor->m_radius, actor->m_position, actor->m_position + Vec3(0.f, 0.f, actor->m_height)))
						{
							GetActor()->m_isPerformingGlorykill = true;
							QueueActionForBeat("GloryKill");
							actor->QueueActionForBeat("GloryDie");
							Vec3 actorToActor = actor->m_position - actorToUpdate->m_position;
							actorToUpdate->TurnInDirection(actorToActor.GetOrientationAboutZDegrees(), actorToUpdate->m_definition.m_physicsData.m_turnSpeed);
						}
					}
				}
			}
		}
	}

	if (g_engine->m_inputSystem->WasKeyJustPressed('Q'))
	{
		float threshold = m_rageConfig.GetValue("rageThreshold", 9999.f);
		if (m_rageAccrued >= threshold && m_rageState == RageStates::NORMAL)
		{
			m_rageState = RageStates::RAGE_STARTUP;
			if (m_rageTimer != nullptr)
			{
				delete m_rageTimer;
				m_rageTimer = nullptr;
			}

			SoundID buildupSound = g_engine->m_audioSystem->CreateOrGetSound(m_rageConfig.GetValue("rageBuildupSound", ""));
			SoundPlaybackID buildupChannel = g_engine->m_audioSystem->StartSound(buildupSound, false, 6.f);

			float buildupTime = g_engine->m_audioSystem->GetSoundLength(buildupSound) / g_engine->m_audioSystem->GetChannelSampleRate(buildupChannel);

			m_rageTimer = new Timer(buildupTime, m_game->m_gameClock);
			m_rageTimer->Start();
		}
	}

	if (g_engine->m_inputSystem->WasKeyJustPressed('U'))
	{
		m_trauma += .5f;
	}

	if (g_engine->m_inputSystem->WasKeyJustPressed('1') && m_rageState != RageStates::RAGING)
	{
		GetActor()->EquipWeapon(WeaponDefinition::s_weaponDefs[(int)WeaponTypes::PISTOL]);
	}
	if (g_engine->m_inputSystem->WasKeyJustPressed('2') && m_rageState != RageStates::RAGING)
	{
		GetActor()->EquipWeapon(WeaponDefinition::s_weaponDefs[(int)WeaponTypes::SHOTGUN]);
	}

	if (g_engine->m_inputSystem->IsKeyDown('T'))
	{
		m_game->m_gameClock->SetTimeScale(.1f);
	}

	if (g_engine->m_inputSystem->WasKeyJustReleased('T'))
	{
		m_game->m_gameClock->SetTimeScale(1.f);
	}

	if (g_engine->m_inputSystem->WasKeyJustPressed('F'))
	{
		GetActor()->isPossessedByPlayer = false;
		GetActor()->OnUnPossessed();
		Possess(ActorHandle::INVALID);
	}

	
	UpdateCamera();
}

void Player::UpdateController([[maybe_unused]] float deltaSeconds)
{
	XboxController controller = g_engine->m_inputSystem->GetController(m_controllerIndex);

	Actor* actorToUpdate = GetActor();
	Mat44 playerOrientation = m_orientation.GetAsMatrix_IFwd_JLeft_KUp();

	Vec3 playerIBasis = playerOrientation.GetIBasis3D();
	playerIBasis.z = 0.f;
	Vec3 playerJBasis = playerOrientation.GetJBasis3D();
	playerJBasis.z = 0.f;

	float speedToUseForMovement = actorToUpdate->m_definition.m_physicsData.m_walkSpeed;
	if (controller.IsButtonDown(XboxButtonID::A))
	{
		speedToUseForMovement = actorToUpdate->m_definition.m_physicsData.m_runSpeed;
	}


	if (controller.GetLeftStick().GetPosition().y != 0.f)
	{
		if (fabsf(controller.GetLeftStick().GetPosition().y) > .3f)
		{
			playerIBasis *= controller.GetLeftStick().GetPosition().y;
			GetActor()->MoveInDirection(playerIBasis, speedToUseForMovement);
		}
		
		
	}

	if (controller.GetLeftStick().GetPosition().x != 0.f)
	{
		if (fabsf(controller.GetLeftStick().GetPosition().x) > .3f)
		{
			playerJBasis *= -controller.GetLeftStick().GetPosition().x;
			GetActor()->MoveInDirection(playerJBasis, speedToUseForMovement);
		}
		
	}

	if (controller.GetRightTrigger() > 0.f)
	{
		GetActor()->m_currentWeapon.Fire(m_position, m_orientation.GetForwardDir_IFwd_JLeft_KUp());
	}

	if (controller.GetRightStick().GetMagnitude() != 0)
	{

		float yawDegrees = m_orientation.m_yawDegrees - controller.GetRightStick().GetPosition().x;
		actorToUpdate->TurnInDirection(yawDegrees, actorToUpdate->m_definition.m_physicsData.m_turnSpeed);

		m_orientation.m_pitchDegrees -= controller.GetRightStick().GetPosition().y;
		m_orientation.m_pitchDegrees = GetClamped(m_orientation.m_pitchDegrees, -85.f, 85.f);

	}

	if (g_engine->m_inputSystem->WasKeyJustPressed('N'))
	{
		m_map->DebugPossessNextActor();
	}

	if (g_engine->m_inputSystem->WasKeyJustPressed('P'))
	{
		if (m_game->m_gameClock->IsPaused())
		{
			m_game->m_gameClock->Unpause();
		}
		else
		{
			m_game->m_gameClock->Pause();
		}

	}

	if (g_engine->m_inputSystem->WasKeyJustPressed('O'))
	{
		m_game->m_gameClock->StepSingleFrame();
	}

	

	if (controller.WasButtonJustPressed(XboxButtonID::X))
	{
		GetActor()->EquipWeapon(WeaponDefinition::s_weaponDefs[(int)WeaponTypes::PISTOL]);
	}
	if (controller.WasButtonJustPressed(XboxButtonID::Y))
	{
		GetActor()->EquipWeapon(WeaponDefinition::s_weaponDefs[(int)WeaponTypes::SHOTGUN]);
	}

	if (g_engine->m_inputSystem->IsKeyDown('T'))
	{
		m_game->m_gameClock->SetTimeScale(.1f);
	}

	if (g_engine->m_inputSystem->WasKeyJustReleased('T'))
	{
		m_game->m_gameClock->SetTimeScale(1.f);
	}

	if (g_engine->m_inputSystem->WasKeyJustPressed('F'))
	{
		GetActor()->isPossessedByPlayer = false;
		GetActor()->OnUnPossessed();
		Possess(ActorHandle::INVALID);
	}

	float width = m_playerCam->GetCameraViewport().m_maxs.x - m_playerCam->GetCameraViewport().m_mins.x;
	float height = m_playerCam->GetCameraViewport().m_maxs.y - m_playerCam->GetCameraViewport().m_mins.y;
	float aspect = width / height;


	

	m_playerCam->SetPerspectiveView(aspect, m_currentFov, .1f, 100.f);

}

void Player::UpdateCamera()
{
	if (m_trauma > 0.f)
	{
		m_trauma -= .01f;
	}
	float width = m_playerCam->GetCameraViewport().m_maxs.x - m_playerCam->GetCameraViewport().m_mins.x;
	float height = m_playerCam->GetCameraViewport().m_maxs.y - m_playerCam->GetCameraViewport().m_mins.y;
	float aspect = width / height;
	if (m_possessedHandle != ActorHandle::INVALID)
	{
		Actor* actorToUpdate = GetActor();

		if (m_rageState == RageStates::NORMAL)
		{
			if (m_rageTimer == nullptr)
			{
				m_currentFov = actorToUpdate->m_definition.m_cameraData.m_cameraFOVDegrees;
			}
			else
			{
				float fovFraction = (float)m_rageTimer->GetElapsedFraction();
				fovFraction = GetClamped(fovFraction, 0.f, 1.f);

				if (m_rageTimer->HasPeriodElapsed())
				{
					m_rageTimer->Stop();
					delete m_rageTimer;
					m_rageTimer = nullptr;
				}
				fovFraction = SmoothStep(fovFraction);
				m_currentFov = Interpolate(m_rageConfig.GetValue("rageFov", 0.f), actorToUpdate->m_definition.m_cameraData.m_cameraFOVDegrees, fovFraction);
			}
		}
		if (m_rageState == RageStates::RAGE_STARTUP && m_rageTimer != nullptr)
		{
			float fovFraction = (float)m_rageTimer->GetElapsedFraction();
			fovFraction = GetClamped(fovFraction, 0.f, 1.f);
			fovFraction = SmoothStart4(fovFraction);
			m_currentFov = Interpolate(actorToUpdate->m_definition.m_cameraData.m_cameraFOVDegrees, m_rageConfig.GetValue("rageFov", 0.f), fovFraction);
		}
		if (m_rageState == RageStates::WAITING_FOR_RAGE || m_rageState == RageStates::RAGING)
		{
			m_currentFov = m_rageConfig.GetValue("rageFov", 0.f);
		}

		m_trauma = GetClamped(m_trauma, 0.f, 4.f);
		float camShake = m_trauma * m_trauma;

		m_orientation.m_rollDegrees = m_game->m_rng.RollRandomFloatInRange(-camShake, camShake);
	}
	

	m_playerCam->SetPerspectiveView(aspect, m_currentFov, .1f, 100.f);
}

void Player::QueueActionForBeat(std::string const& action)
{
	m_queuedActions.push_back(action);
}

void Player::GloryKill()
{
	if (m_possessedHandle != ActorHandle::INVALID)
	{
		Actor* actor = GetActor();
		if (actor->m_definition.m_name == "Marine")
		{
			score += 1200;
			if (m_uiBeatTimer == nullptr)
			{
				m_uiBeatTimer = new Timer(.5, m_game->m_gameClock);
				m_uiBeatTimer->Start();
			}
			else
			{
				m_uiBeatTimer->Stop();
				m_uiBeatTimer->Start();
			}
			if (actor->m_currentWeapon.m_weaponDef.m_name != "RageMelee")
			{
				int endFrameIndex = actor->m_currentWeapon.m_weaponDef.m_hudData.m_animationGroups[3].m_animations[0]->GetSpriteDefAtTime(100.f).GetSpriteIndex();
				int startFrameIndex = actor->m_currentWeapon.m_weaponDef.m_hudData.m_animationGroups[3].m_animations[0]->GetSpriteDefAtTime(0).GetSpriteIndex();
				int numFrames = (endFrameIndex - startFrameIndex) + 1;
				float animTime = actor->m_currentWeapon.m_weaponDef.m_hudData.m_animationGroups[3].m_secondsPerFrame * (float)numFrames;
				m_gloryKillTimer = new Timer(animTime, m_game->m_gameClock);
				m_gloryKillTimer->Start();
				actor->m_isPerformingGlorykill = false;

				m_rageAccrued += m_rageConfig.GetValue("gloryKillRageBonus", 0.f);
				if (m_rageAccrued >= m_rageConfig.GetValue("rageThreshold", 0.f))
				{
					m_rageAccrued = m_rageConfig.GetValue("rageThreshold", 0.f);
				}
			}
			else
			{
				int endFrameIndex = actor->m_currentWeapon.m_weaponDef.m_hudData.m_animationGroups[4].m_animations[0]->GetSpriteDefAtTime(100.f).GetSpriteIndex();
				int startFrameIndex = actor->m_currentWeapon.m_weaponDef.m_hudData.m_animationGroups[4].m_animations[0]->GetSpriteDefAtTime(0).GetSpriteIndex();
				int numFrames = (endFrameIndex - startFrameIndex) + 1;
				float animTime = actor->m_currentWeapon.m_weaponDef.m_hudData.m_animationGroups[4].m_secondsPerFrame * (float)numFrames;
				m_gloryKillTimer = new Timer(animTime, m_game->m_gameClock);
				m_gloryKillTimer->Start();
				actor->m_isPerformingGlorykill = false;
				actor->m_health += 5;
				if(actor->m_health > 100) { actor->m_health = 100; }
			}
		}
	}
	
}

void Player::Rage()
{
	m_rageState = RageStates::RAGING;
	SoundID screamSound = g_engine->m_audioSystem->CreateOrGetSound(m_rageConfig.GetValue("rageScreamSound", ""));
	g_engine->m_audioSystem->StartSound(screamSound, false, 2.f);
	GetActor()->EquipWeapon(WeaponDefinition::s_weaponDefs[(int)WeaponTypes::RAGE_MELEE]);
	m_trauma = 2.8f;
}

Mat44 Player::GetModelToWorldTransform() const
{
	Mat44 translation = Mat44::MakeTranslation3D(m_position);
	Mat44 orientation = m_orientation.GetAsMatrix_IFwd_JLeft_KUp();
	translation.Append(orientation);

	return translation;
}
