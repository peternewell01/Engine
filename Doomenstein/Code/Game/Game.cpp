#include "Game/Game.hpp"
#include "Game/App.hpp"
#include "Game/Player.hpp"
#include "Game/Prop.hpp"
#include "Game/TileDefinition.hpp"
#include "Game/WeaponDefinition.hpp"
#include "Game/Tile.hpp"
#include "Game/Map.hpp"
#include "Game/MusicManager.hpp"
#include "Game/SinistarController.hpp"
#include "Game/Actor.hpp"
#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Math/RandomNumberGenerator.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Input/InputSystem.hpp"
#include "Engine/Core/VertexUtils.hpp"
#include "Engine/Core/Time.hpp"
#include "Engine/Audio/AudioSystem.hpp"
#include "Engine/Renderer/SimpleTriangleFont.hpp"
#include "Engine/Renderer/Camera.hpp"
#include "Engine/Renderer/Texture.hpp"
#include "Engine/Math/AABB2.hpp"
#include "Engine/Core/Clock.hpp"
#include "Engine/Math/Mat44.hpp"
#include "Engine/Math/Vec4.hpp"
#include "Engine/Math/EulerAngles.hpp"
#include "Engine/Renderer/BitmapFont.hpp"
#include "Engine/Core/VertexPCUTBN.hpp"
#include "Engine/Core/Clock.hpp"
#include "Engine/Core/DebugRender.hpp"
#include "Engine/Core/NamedStrings.hpp"
#include "Engine/Renderer/SpriteAnimDefinition.hpp"


#define UNUSED(x) (void)(x);


Game::Game()
{
	
	m_gameClock = new Clock(Clock::GetSystemClock());

	m_uiCamera = new Camera();
	m_debugCam = new Camera();

	m_uiCamera->SetOrthoView(Vec2(0,0), Vec2(SCREEN_SIZE_X, SCREEN_SIZE_Y));

	g_engine->m_renderer->SetRasterizerMode(RasterizerMode::SOLID_CULL_BACK);

	SubscribeEventCallbackFunction("SetSunPos", Command_SetSunPosition);

	SoundID sound = g_engine->m_audioSystem->CreateOrGetSound(g_gameConfigBlackboard.GetValue("mainMenuMusic", ""));
	g_engine->m_audioSystem->CreateOrGetSound(g_gameConfigBlackboard.GetValue("gameMusic", ""));
	g_engine->m_audioSystem->CreateOrGetSound(g_gameConfigBlackboard.GetValue("buttonClickSound", ""));
	g_engine->m_audioSystem->CreateOrGetSound("Data/Audio/Music/Hellsinger2Loop.mp3");
	m_music = g_engine->m_audioSystem->StartSound(sound, true, g_gameConfigBlackboard.GetValue("musicVolume", -1.f));
	g_engine->m_audioSystem->CreateOrGetSound("Data/Audio/SinistarRoar.mp3", AudioPlayMode::MODE_3D);
	g_engine->m_audioSystem->CreateOrGetSound("Data/Audio/Lightning.mp3", AudioPlayMode::MODE_3D);
	
	m_sunDirection = Vec3(2, 1, -1);
	m_sunIntensity = .85f;
	m_ambientIntensity = .35f;

	m_testFont = g_engine->m_renderer->CreateOrGetFontFromFile("Data/Fonts/SquirrelFixedFont");

	Collision collisionData;
	Physics physicsData;
	ActorCameraData cameraData;
	AI aiData;
	Inventory inventoryData;
	VisualData visualData;
	std::vector<ActorSounds> soundData;
	XmlDocument actorDefXML;
	actorDefXML.LoadFile("Data/XML/ActorDefinitions.xml");
	XmlDocument projectileActorXML;
	projectileActorXML.LoadFile("Data/XML/ProjectileActorDefinitions.xml");


	for (int actorDefIndex = 0; actorDefIndex < (int)ActorTypes::NUM; ++actorDefIndex)
	{
		std::string actorName;
		switch (actorDefIndex)
		{
			case (int)ActorTypes::SPAWN_POINT:
			actorName = "SpawnPoint";
			break;
			
			case (int)ActorTypes::MARINE:
			actorName = "Marine";
			break;

			case (int)ActorTypes::DEMON:
			actorName = "Demon";
			break;

			case (int)ActorTypes::SINISTAR:
			actorName = "Sinistar";
			break;
			
			case (int)ActorTypes::PLASMA_PROJECTILE:
			actorName = "PlasmaProjectile";
			break;

			case (int)ActorTypes::BLOOD_HIT:
			actorName = "BloodSplatter";
			break;

			case (int)ActorTypes::BULLET_HIT:
			actorName = "BulletHit";
			break;

			case(int)ActorTypes::LIGHTNING_BOLT:
				actorName = "LightningBolt";
				break;
		}

		XmlElement* element = actorDefXML.RootElement()->FirstChildElement();
		if (actorName == "PlasmaProjectile" || actorName == "LightningBolt")
		{
			element = projectileActorXML.RootElement()->FirstChildElement();
		}
		
		while(element->FirstAttribute()->Value() != actorName)
		{
			std::string elementValue = element->FirstAttribute()->Value();
			element = element->NextSiblingElement();
		}


		if (actorName == "SpawnPoint")
		{
			bool isVisible = false;
			int health = 0;
			int stun = 0;
			float corpseLifetime = 0.f;
			ActorFactions baseFaction = ActorFactions::NEUTRAL;
			bool canBePossessed = false;
			ActorDefinition definition = ActorDefinition(collisionData, physicsData, cameraData, aiData, inventoryData, isVisible, health, stun, corpseLifetime, baseFaction, canBePossessed, "SpawnPoint", visualData, false, soundData);

			ActorDefinition::s_actorDefs.push_back(definition);
			continue;
		}

			bool isVisible = ParseXmlAttribute(*element, "visible", false);
			int health = ParseXmlAttribute(*element, "health", 0);
			int stun = ParseXmlAttribute(*element, "maxStun", 0);
			float corpseLifetime = ParseXmlAttribute(*element, "corpseLifetime", -1.f);
			std::string baseFactionString = ParseXmlAttribute(*element, "faction", " ");
			ActorFactions baseFaction = ActorFactions::NEUTRAL;
			bool canBePossessed = ParseXmlAttribute(*element, "canBePossessed", false);
			bool dieOnSpawn = ParseXmlAttribute(*element, "dieOnSpawn", false);
			if (element->FirstChildElement("Collision") != nullptr)
			{
				collisionData.m_physicsRadius = ParseXmlAttribute(*element->FirstChildElement("Collision"), "radius", -1.f);
				collisionData.m_physicsHeight = ParseXmlAttribute(*element->FirstChildElement("Collision"), "height", -1.f);
				collisionData.m_collidesWithWorld = ParseXmlAttribute(*element->FirstChildElement("Collision"), "collidesWithWorld", false);
				collisionData.m_collidesWithActors = ParseXmlAttribute(*element->FirstChildElement("Collision"), "collidesWithActors", false);
				collisionData.m_dieOnCollide = ParseXmlAttribute(*element->FirstChildElement("Collision"), "dieOnCollide", false);
				std::string damageRange = ParseXmlAttribute(*element->FirstChildElement("Collision"), "damageOnCollide", "0-0");
				Strings minMaxValues = SplitStringOnDelimiter(damageRange, '-');
				float mins = static_cast<float>(stoi(minMaxValues[0]));
				float maxs = static_cast<float>(stoi(minMaxValues[1]));
				collisionData.m_damageOnCollide = FloatRange(mins, maxs);
				collisionData.m_impulseOnCollide = ParseXmlAttribute(*element->FirstChildElement("Collision"), "impulseOnCollide", 0.f);
			}

			if (element->FirstChildElement("Physics"))
			{
				physicsData.m_simulated = ParseXmlAttribute(*element->FirstChildElement("Physics"), "simulated", false);
				physicsData.m_flying = ParseXmlAttribute(*element->FirstChildElement("Physics"), "flying", false);
				physicsData.m_walkSpeed = ParseXmlAttribute(*element->FirstChildElement("Physics"), "walkSpeed", -1.f);
				physicsData.m_runSpeed = ParseXmlAttribute(*element->FirstChildElement("Physics"), "runSpeed", -1.25f);
				physicsData.m_drag = ParseXmlAttribute(*element->FirstChildElement("Physics"), "drag", -1.f);
				physicsData.m_turnSpeed = ParseXmlAttribute(*element->FirstChildElement("Physics"), "turnSpeed", -1.f);
			}
			
			if (element->FirstChildElement("Camera") != nullptr)
			{
				cameraData.m_eyeHeight = ParseXmlAttribute(*element->FirstChildElement("Camera"), "eyeHeight", -1.f);
				cameraData.m_cameraFOVDegrees = ParseXmlAttribute(*element->FirstChildElement("Camera"), "cameraFOV", -1.f);
			}
			
			if (element->FirstChildElement("AI") != nullptr)
			{
				aiData.m_aiEnabled = ParseXmlAttribute(*element->FirstChildElement("AI"), "aiEnabled", false);
				aiData.m_sightRadius = ParseXmlAttribute(*element->FirstChildElement("AI"), "sightRadius", -1.f);
				aiData.m_sightAngle = ParseXmlAttribute(*element->FirstChildElement("AI"), "sightAngle", -1.f);
			}

			if (element->FirstChildElement("Inventory") != nullptr)
			{
				XmlElement* inventoryElem = element->FirstChildElement("Inventory")->FirstChildElement();
				while (inventoryElem != nullptr)
				{
					std::string weaponString = ParseXmlAttribute(*inventoryElem, "name", "");
					inventoryData.m_ownedWeapons.push_back(weaponString);
					inventoryElem = inventoryElem->NextSiblingElement();
				}
			}

			if (element->FirstChildElement("Visuals") != nullptr)
			{
				visualData.m_animationGroups.clear();
				XmlElement* visualElem = element->FirstChildElement("Visuals");
				
				std::string parseText = ParseXmlAttribute(*visualElem, "size", "");
				visualData.m_size.SetFromText(parseText.c_str());
				parseText = ParseXmlAttribute(*visualElem, "pivot", "");
				visualData.m_pivot.SetFromText(parseText.c_str());
				visualData.m_renderLit = ParseXmlAttribute(*visualElem, "renderLit", false);
				visualData.m_renderRounded = ParseXmlAttribute(*visualElem, "renderRounded", false);
				visualData.m_shader = ParseXmlAttribute(*visualElem, "shader", false);
				parseText = ParseXmlAttribute(*visualElem, "billboardType", "");

				if (parseText == "WorldUpFacing")
				{
					visualData.m_billboardType = BillboardType::WORLD_UP_FACING;
				}
				if (parseText == "WorldUpOpposing")
				{
					visualData.m_billboardType = BillboardType::WORLD_UP_OPPOSING;
				}
				if (parseText == "FullOpposing")
				{
					visualData.m_billboardType = BillboardType::FULL_OPPOSING;
				}

				parseText = ParseXmlAttribute(*visualElem, "spriteSheet", "");
				Texture* texture = g_engine->m_renderer->CreateOrGetTextureFromFile(parseText.c_str());
				
				visualData.m_texture = texture;
				parseText = ParseXmlAttribute(*visualElem, "cellCount", "");
				Strings dimensions = SplitStringOnDelimiter(parseText, ',');
				IntVec2 intVecDimensions = IntVec2(stoi(dimensions[0]), stoi(dimensions[1]));

				SpriteSheet* spriteSheet = new SpriteSheet(*texture, intVecDimensions);

				XmlElement* animElem = visualElem->FirstChildElement("AnimationGroup");
				while (animElem != nullptr)
				{
					
					AnimationGroup animationGroup;

					animationGroup.m_name = ParseXmlAttribute(*animElem, "name", "");
					animationGroup.m_scaleBySpeed = ParseXmlAttribute(*animElem, "scaleBySpeed", false);
					animationGroup.m_secondsPerFrame = ParseXmlAttribute(*animElem, "secondsPerFrame", -1.f);
					std::string playbackString = ParseXmlAttribute(*animElem, "playbackMode", "");

					if (playbackString == "Once")
					{
						animationGroup.m_playbackType = SpriteAnimPlaybackType::ONCE;
					}
					if (playbackString == "Loop")
					{
						animationGroup.m_playbackType = SpriteAnimPlaybackType::LOOP;
					}
					if (playbackString == "PingPong")
					{
						animationGroup.m_playbackType = SpriteAnimPlaybackType::PINGPONG;
					}

					XmlElement* directionElem = animElem->FirstChildElement("Direction");

					while (directionElem != nullptr)
					{
						Vec3 direction;
						direction.SetFromText(ParseXmlAttribute(*directionElem, "vector", "").c_str());
						direction = direction.GetNormalized();

						int startIndex = ParseXmlAttribute(*directionElem->FirstChildElement(), "startFrame", -1);
						int endIndex = ParseXmlAttribute(*directionElem->FirstChildElement(), "endFrame", -1);

						SpriteAnimDefinition* spriteAnim = new SpriteAnimDefinition(*spriteSheet, 1/animationGroup.m_secondsPerFrame, startIndex, endIndex, animationGroup.m_playbackType);

						animationGroup.m_animations.push_back(spriteAnim);
						animationGroup.m_directions.push_back(direction);
						directionElem = directionElem->NextSiblingElement("Direction");
					}

					visualData.m_animationGroups.push_back(animationGroup);

					animElem = animElem->NextSiblingElement("AnimationGroup");
				}
				
			}

			if (element->FirstChildElement("Sounds"))
			{
				XmlElement* soundElem = element->FirstChildElement("Sounds")->FirstChildElement("Sound");
				while (soundElem != nullptr)
				{
					ActorSounds newSound;
					newSound.m_name = ParseXmlAttribute(*soundElem, "sound", "");
					newSound.soundPath = ParseXmlAttribute(*soundElem, "name", "");

					g_engine->m_audioSystem->CreateOrGetSound(newSound.soundPath, AudioPlayMode::MODE_3D);

					soundData.push_back(newSound);

					soundElem = soundElem->NextSiblingElement("Sound");
				}
			}
			if (baseFactionString == "Marine")
			{
				baseFaction = ActorFactions::MARINE;
			}
			if (baseFactionString == "Demon")
			{
				baseFaction = ActorFactions::DEMON;
			}
			if (baseFactionString == "NEUTRAL")
			{
				baseFaction = ActorFactions::NEUTRAL;
			}

			ActorDefinition definition = ActorDefinition(collisionData, physicsData, cameraData, aiData, inventoryData, isVisible, health, stun, corpseLifetime, baseFaction, canBePossessed, actorName, visualData, dieOnSpawn, soundData);

			ActorDefinition::s_actorDefs.push_back(definition);

			soundData.clear();
		
	}


	HUDData hudData;
	std::vector<ActorSounds> weaponSounds;
	XmlDocument weaponDefXML;
	weaponDefXML.LoadFile("Data/XML/WeaponDefinitions.xml");

	for (int weaponDefIndex = 0; weaponDefIndex < (int)WeaponTypes::NUM; ++weaponDefIndex)
	{
		std::string weaponName;
		std::string nameString;
		switch (weaponDefIndex)
		{
		case (int)WeaponTypes::PISTOL:
			weaponName = "Pistol";
			nameString = "ray";
			break;

		case (int)WeaponTypes::SHOTGUN:
			weaponName = "Shotgun";
			nameString = "projectile";
			break;

		case (int)WeaponTypes::DEMON_MELEE:
			weaponName = "DemonMelee";
			nameString = "melee";
			break;
		case (int)WeaponTypes::RAGE_MELEE:
			weaponName = "RageMelee";
			nameString = "ray";
			break;
		}
		
		std::string countString = nameString + "Count";
		std::string damageString = nameString + "Damage";
		std::string coneString = nameString + "Cone";
		std::string impulseString = nameString + "Impulse";
		std::string rangeString = nameString + "Range";
		std::string actorString = nameString + "Actor";

		XmlElement* element = weaponDefXML.RootElement()->FirstChildElement();
		while (element->FirstAttribute()->Value() != weaponName)
		{
			std::string elementValue = element->FirstAttribute()->Value();
			element = element->NextSiblingElement();
		}

		float refireTime = ParseXmlAttribute(*element, "refireTime", -1.f);
		float reloadTime = ParseXmlAttribute(*element, "reloadTime", -1.f);
		int ammo = ParseXmlAttribute(*element, "ammoPerMag", -1);
		float projectileCount = ParseXmlAttribute(*element, countString.c_str(), -1.f);
		float cone = ParseXmlAttribute(*element, coneString.c_str(), -1.f);
		float impulse = ParseXmlAttribute(*element, impulseString.c_str(), -1.f);
		float range = ParseXmlAttribute(*element, rangeString.c_str(), -1.f);
		int stun = ParseXmlAttribute(*element, "stunPerShot", -1);
		float stunMod = ParseXmlAttribute(*element, "perfectModifier", -1.f);
		float meleeAngle = ParseXmlAttribute(*element, "angle", -1.f);
		float meleeRadius = ParseXmlAttribute(*element, "radius", -1.f);
		float trauma = ParseXmlAttribute(*element, "trauma", -1.f);
		std::string damageRangeString = ParseXmlAttribute(*element, damageString.c_str(), "");
		Strings damageRange = SplitStringOnDelimiter(damageRangeString, '-');
		float mins = 0.f;
		float maxs = 0.f;
		if ((int)damageRange.size() > 0)
		{
			mins = static_cast<float>(atof(damageRange[0].c_str()));
			maxs = static_cast<float>(atof(damageRange[1].c_str()));
		}
		
		FloatRange damage = FloatRange(mins, maxs);
		std::string actorDefString = ParseXmlAttribute(*element, actorString.c_str(), "");
		ActorDefinition projectileActor;
		float projectileSpeed = 0.f;
		if (actorDefString == "PlasmaProjectile")
		{
			projectileActor = ActorDefinition::s_actorDefs[(int)ActorTypes::PLASMA_PROJECTILE];
			projectileSpeed = ParseXmlAttribute(*element, "projectileSpeed", -1.f); 
			
		}

		if (element->FirstChildElement("HUD") != nullptr)
		{
			hudData.m_hudTexture = ParseXmlAttribute(*element->FirstChildElement("HUD"), "baseTexture", "");
			hudData.m_reticleTexture = ParseXmlAttribute(*element->FirstChildElement("HUD"), "reticleTexture", "");
			hudData.m_weaponTexture = ParseXmlAttribute(*element->FirstChildElement("HUD"), "weaponTexture", "");
			std::string reticleSizeString = ParseXmlAttribute(*element->FirstChildElement("HUD"), "reticleSize", "");
			hudData.m_reticleSize.SetFromText(reticleSizeString.c_str());

			XmlElement* animationElem = element->FirstChildElement("HUD")->FirstChildElement("Animation");
			while (animationElem != nullptr)
			{
				AnimationGroup animationGroup;
				animationGroup.m_name = ParseXmlAttribute(*animationElem, "name", "");
				if (animationGroup.m_name == "Idle")
				{
					animationGroup.m_playbackType = SpriteAnimPlaybackType::LOOP;
				}
				else
				{
					animationGroup.m_playbackType = SpriteAnimPlaybackType::ONCE;
				}

				animationGroup.m_secondsPerFrame = ParseXmlAttribute(*animationElem, "secondsPerFrame", -1.f);
				animationGroup.m_scaleBySpeed = false;
				std::string animTexture = ParseXmlAttribute(*animationElem, "spriteSheet", "");

				Texture* texture = g_engine->m_renderer->CreateOrGetTextureFromFile(animTexture.c_str());
				std::string sheetLayout = ParseXmlAttribute(*animationElem, "cellCount", "");
				Strings layoutStrings = SplitStringOnDelimiter(sheetLayout, ',');
				IntVec2 intVecLayout;
				intVecLayout.x = stoi(layoutStrings[0]);
				intVecLayout.y = stoi(layoutStrings[1]);

				SpriteSheet* spriteSheet = new SpriteSheet(*texture, intVecLayout);

				int startIndex = ParseXmlAttribute(*animationElem, "startFrame", -1);
				int endIndex = ParseXmlAttribute(*animationElem, "endFrame", -1);

				SpriteAnimDefinition* animation = new SpriteAnimDefinition(*spriteSheet, 1 / animationGroup.m_secondsPerFrame, startIndex, endIndex, animationGroup.m_playbackType);

				animationGroup.m_animations.push_back(animation);

				hudData.m_animationGroups.push_back(animationGroup);

				animationElem = animationElem->NextSiblingElement("Animation");
			}
		}

		if (element->FirstChildElement("Sounds"))
		{
			XmlElement* soundElem = element->FirstChildElement("Sounds")->FirstChildElement("Sound");
			while (soundElem != nullptr)
			{
				
				ActorSounds newSound;
				newSound.m_name = ParseXmlAttribute(*soundElem, "sound", "");
				newSound.soundPath = ParseXmlAttribute(*soundElem, "name", "");

				g_engine->m_audioSystem->CreateOrGetSound(newSound.soundPath, AudioPlayMode::MODE_3D);

				weaponSounds.push_back(newSound);

				soundElem = soundElem->NextSiblingElement("Sound");
			}
		}
		

		WeaponDefinition weaponDef = WeaponDefinition(refireTime, weaponName, projectileCount, cone, range, meleeAngle, meleeRadius, projectileActor, damage, impulse, projectileSpeed, hudData, weaponSounds, ammo, reloadTime, stun, stunMod, trauma);

		WeaponDefinition::s_weaponDefs.push_back(weaponDef);

		weaponSounds.clear();
		hudData.m_animationGroups.clear();
	}


	MusicData musicData;
	XmlDocument mapDefXML;
	mapDefXML.LoadFile("Data/XML/MapDefinitions.xml");


	for (int mapIndex = 0; mapIndex < (int)MapType::NUM; ++mapIndex)
	{
		std::string mapName;
		switch (mapIndex)
		{
			case (int)MapType::TEST_MAP:
			mapName = "TestMap";
			break;

			case (int)MapType::MP_MAP:
			mapName = "MPMap";
			break;

			case (int)MapType::TEST_CUSTOM:
			mapName = "TestCustom";
			break;

			case (int)MapType::ENDLESS_MAP:
			mapName = "EndlessMap";
			break;

			case (int)MapType::SECRET_MAP:
			mapName = "SecretMap";
			break;
		}

		XmlElement* element = mapDefXML.RootElement()->FirstChildElement();
		while (element->FirstAttribute()->Value() != mapName)
		{
			std::string elementValue = element->FirstAttribute()->Value();
			element = element->NextSiblingElement();
		}
		
		std::string mapTextureName = ParseXmlAttribute(*element, "spriteSheetTexture", "");
		std::string dimensionsString = ParseXmlAttribute(*element, "spriteSheetCellCount", "");
		Strings stringXY = SplitStringOnDelimiter(dimensionsString, ',');
		IntVec2 spriteSheetDimensions = IntVec2(stoi(stringXY[0]), stoi(stringXY[1]));
		Texture* mapTexture = g_engine->m_renderer->CreateOrGetTextureFromFile(mapTextureName.c_str());
		int height = ParseXmlAttribute(*element, "height", 0);
		SpriteSheet* mapSpriteSheet = new SpriteSheet(*mapTexture, spriteSheetDimensions);

		//Make SpawnInfos vector
		std::vector<SpawnInfo> spawnInfos;
		XmlElement* spawnInfoElement = element->FirstChildElement("SpawnInfos")->FirstChildElement("SpawnInfo");
		while (spawnInfoElement)
		{
			SpawnInfo tempInfo;
			std::string actorPos = ParseXmlAttribute(*spawnInfoElement, "position", "");
			std::string actorRot = ParseXmlAttribute(*spawnInfoElement, "orientation", "");
			if (actorRot != "")
			{
				tempInfo.orientation.SetFromText(actorRot.c_str());
			}
			else
			{
				tempInfo.orientation = EulerAngles(0.f, 0.f, 0.f);
			}
			std::string actorType = ParseXmlAttribute(*spawnInfoElement, "actor", "");
			tempInfo.position.SetFromText(actorPos.c_str());
			

			bool isStatic = false;
			if (actorType == "Demon")
			{
				tempInfo.definition = ActorDefinition::s_actorDefs[(int)ActorTypes::DEMON];

			}
			if (actorType == "Marine")
			{
				tempInfo.definition = ActorDefinition::s_actorDefs[(int)ActorTypes::MARINE];
			}
			if (actorType == "SpawnPoint")
			{
				tempInfo.definition = ActorDefinition::s_actorDefs[(int)ActorTypes::SPAWN_POINT];
				isStatic = true;
			}

			spawnInfos.push_back(tempInfo);

			spawnInfoElement = spawnInfoElement->NextSiblingElement("SpawnInfo");
		}

		if (element->FirstChildElement("MusicData") != nullptr)
		{
			XmlElement* musicElem = element->FirstChildElement("MusicData");
			musicData.m_musicIntroPath = ParseXmlAttribute(*musicElem, "introMusic", "");
			musicData.m_musicLoopPath = ParseXmlAttribute(*musicElem, "loopPortion", "");
			musicData.m_bpm = ParseXmlAttribute(*musicElem, "musicBPM", -1.f);
			musicData.m_offset = ParseXmlAttribute(*musicElem, "musicOffset", 0.f);
		}

		MapDefinition mapDef = MapDefinition(spawnInfos, mapSpriteSheet, mapName, height, musicData);

		MapDefinition::s_mapDefs.push_back(mapDef);

	}

	XmlDocument tileDefXML;
	tileDefXML.LoadFile("Data/XML/TileDefinition.xml");

	for (int tileIndex = 0; tileIndex < (int)TileType::NUM; ++tileIndex)
	{
		std::string name;
		switch (tileIndex)
		{
		case (int)TileType::WALL:
			name = "WALL";
			break;

		case (int)TileType::FLOOR:
			name = "FLOOR";
			break;

		case (int)TileType::CEILING:
			name = "CEILING";
			break;

		case (int)TileType::AIR:
			name = "AIR";
			break;

		case (int)TileType::INNER_ARENA_WALL:
			name = "INNER_ARENA_WALL";
			break;
		}

		bool isSolid = ParseXmlAttribute(*tileDefXML.RootElement()->FirstChildElement(name.c_str()), "isSolid", false);
		int uvIndex = ParseXmlAttribute(*tileDefXML.RootElement()->FirstChildElement(name.c_str()), "UVs", -1);
		Vec2 minUVs;
		Vec2 maxUVs;
		AABB2 tileUVs;

		if (name != "AIR")
		{
			MapDefinition::s_mapDefs[0].m_mapSpriteSheet->GetUVs(minUVs, maxUVs, uvIndex);
			tileUVs = AABB2(minUVs, maxUVs);

		}
		TileDefinition::s_tileDefs.push_back(TileDefinition(isSolid, tileUVs, name));

	}

	for (int mapDefIndex = 0; mapDefIndex < (int)MapDefinition::s_mapDefs.size(); ++mapDefIndex)
	{
		std::string defaultName = g_gameConfigBlackboard.GetValue("defaultMap", "");
		if (MapDefinition::s_mapDefs[mapDefIndex].m_name == defaultName)
		{
			m_currentMap = new Map(MapDefinition::s_mapDefs[mapDefIndex], this);
			m_loadedMaps.push_back(m_currentMap);
			
		}
		else
		{
			Map* newMap = new Map(MapDefinition::s_mapDefs[mapDefIndex], this);
			m_loadedMaps.push_back(newMap);
		}
	}

	

	g_engine->m_devConsole->AddLine(DevConsole::INFO_MAJOR, "Controls");
	g_engine->m_devConsole->AddLine(DevConsole::INFO_MAJOR, "Mouse - Look around");
	g_engine->m_devConsole->AddLine(DevConsole::INFO_MAJOR, "LMB (Press when not Raging) - Shoot");
	g_engine->m_devConsole->AddLine(DevConsole::INFO_MAJOR, "LMB (Hold when Raging) - Punch");
	g_engine->m_devConsole->AddLine(DevConsole::INFO_MAJOR, "WASD - Move forward/back and side to side");
	g_engine->m_devConsole->AddLine(DevConsole::INFO_MAJOR, "Shift - Sprint (while held)");
	g_engine->m_devConsole->AddLine(DevConsole::INFO_MAJOR, "Q (with rage bar full) - Rage");
	g_engine->m_devConsole->AddLine(DevConsole::INFO_MAJOR, "E (while enemy is flashing) - Glory Kill");
	g_engine->m_devConsole->AddLine(DevConsole::INFO_MAJOR, "P - Pause");
	g_engine->m_devConsole->AddLine(DevConsole::INFO_MAJOR, "O - Step single frame");
	g_engine->m_devConsole->AddLine(DevConsole::INFO_MAJOR, "T - Slow motion (while held)");
	g_engine->m_devConsole->AddLine(DevConsole::INFO_MAJOR, "J - Kill Player");
	g_engine->m_devConsole->AddLine(DevConsole::INFO_MAJOR, "1 - Equip Pistol");
	g_engine->m_devConsole->AddLine(DevConsole::INFO_MAJOR, "2 - Equip Shotgun");
}

Game::~Game()
{
	delete m_uiCamera;
	m_uiCamera = nullptr;

	for (int mapIndex = 0; mapIndex < (int)m_loadedMaps.size(); ++mapIndex)
	{
		delete m_loadedMaps[mapIndex];
		m_loadedMaps[mapIndex] = nullptr;
	}
	

	g_engine->m_audioSystem->StopSound(m_music);
}

void Game::Update() 
{
	UpdateCamera();
	if (m_currentState != m_nextState)
	{
		m_currentState = m_nextState;
	}
	if (m_currentState == ATTRACT_MODE)
	{
		UpdateAttractMode();
		return;
	}
	if (m_currentState == LOBBY_MODE)
	{
		UpdateLobbyMode();
		return;
	}
	if (m_currentState == LEVEL_SELECT_MODE)
	{
		UpdateLevelSelect();
		return;
	}
	if (m_currentState == GAME_OVER_SCREEN || m_currentState == VICTORY_SCREEN)
	{
		UpdateEndScreen();
		return;
	}

	
	
	g_musicManager->UpdateBeats();

	if (!g_engine->m_audioSystem->IsPlaying(*g_musicManager->m_currentTrack) && m_isEndlessMode)
	{
		if (*g_musicManager->m_currentTrack == g_musicManager->m_music)
		{
			g_musicManager->m_currentTrack = &g_musicManager->m_nextTrack;

			SoundID musicLoop = g_engine->m_audioSystem->CreateOrGetSound(g_gameConfigBlackboard.GetValue("gameLoopMusic", ""));
			unsigned long long loopLength = g_engine->m_audioSystem->GetSoundLength(musicLoop);
			float totalLength = (float)loopLength / g_engine->m_audioSystem->GetChannelSampleRate(*g_musicManager->m_currentTrack);
			totalLength -= .2f;
			g_musicManager->m_music = g_engine->m_audioSystem->StartSoundOnDelay(musicLoop, totalLength, false, .3f);
		}
		else if (*g_musicManager->m_currentTrack == g_musicManager->m_nextTrack)
		{
			g_musicManager->m_currentTrack = &g_musicManager->m_music;

			SoundID musicLoop = g_engine->m_audioSystem->CreateOrGetSound(g_gameConfigBlackboard.GetValue("gameLoopMusic", ""));
			unsigned long long loopLength = g_engine->m_audioSystem->GetSoundLength(musicLoop);
			float totalLength = (float)loopLength / g_engine->m_audioSystem->GetChannelSampleRate(*g_musicManager->m_currentTrack);
			totalLength -= .2f;
			g_musicManager->m_nextTrack = g_engine->m_audioSystem->StartSoundOnDelay(musicLoop, totalLength, false, .3f);
		}
			
	}
	if (!g_engine->m_audioSystem->IsPlaying(*g_musicManager->m_currentTrack) && !m_isEndlessMode)
	{
		m_nextState = VICTORY_SCREEN;
	}



	UpdateInput();
	UpdateController();
	m_currentMap->UpdateActors();

	std::string performanceDataText = "FPS: ";

	performanceDataText.append(std::to_string(RoundDownToInt(static_cast<float>(m_gameClock->GetFrameRate()))));

	DebugAddScreenText(performanceDataText, AABB2(900.f, 775.f, 1600.f, 800.f), 100.f, Vec2(0.f, 0.f), 0.f);

	if (g_theApp->m_isPaused) {
		Clock::GetSystemClock().SetTimeScale(0.0);
	}

	DeleteGarbageEntities();
}

void Game::UpdateAttractMode()
{
	XboxController const& controller = g_engine->m_inputSystem->GetController(0);
	
	
	

	if (g_engine->m_inputSystem->WasKeyJustPressed(' '))
	{
		m_nextState = LEVEL_SELECT_MODE;
		SoundID clickSound = g_engine->m_audioSystem->CreateOrGetSound(g_gameConfigBlackboard.GetValue("buttonClickSound", ""));
		g_engine->m_audioSystem->StartSound(clickSound, false, .2f);
	}

	if (controller.WasButtonJustPressed(XboxButtonID::START) || controller.WasButtonJustPressed(XboxButtonID::A))
	{
		m_nextState = LEVEL_SELECT_MODE;
		SoundID clickSound = g_engine->m_audioSystem->CreateOrGetSound(g_gameConfigBlackboard.GetValue("buttonClickSound", ""));
		g_engine->m_audioSystem->StartSound(clickSound, false, .2f);
	}
}

void Game::UpdateLobbyMode()
{
	XboxController const& controller = g_engine->m_inputSystem->GetController(0);

	if (m_keyboardJoined && m_controllerJoined)
	{
		AABB2 viewport = AABB2(0.f, 0.f, (float)g_engine->m_window->GetClientDimensions().x, ((float)g_engine->m_window->GetClientDimensions().y) * .5f);
		m_players[0]->m_playerCam->SetViewport(viewport);
		m_players[0]->m_playerUICam->SetViewport(viewport);
		viewport = AABB2(0.f, ((float)g_engine->m_window->GetClientDimensions().y) * .5f, (float)g_engine->m_window->GetClientDimensions().x, (float)g_engine->m_window->GetClientDimensions().y);
		m_players[1]->m_playerCam->SetViewport(viewport);
		m_players[1]->m_playerUICam->SetViewport(viewport);
	}

	if (g_engine->m_inputSystem->WasKeyJustPressed(' ') && !m_keyboardJoined)
	{
		Player* player = new Player(this, m_currentMap);
		SoundID clickSound = g_engine->m_audioSystem->CreateOrGetSound(g_gameConfigBlackboard.GetValue("buttonClickSound", ""));
		g_engine->m_audioSystem->StartSound(clickSound, false, .2f);
		if (m_controllerJoined)
		{
			player->m_playerIndex = 1;
			
		}
		else
		{
			player->m_playerIndex = 0;
		}
		player->m_controllerIndex = -1;
		m_players.push_back(player);
		m_keyboardJoined = true;
		
	}
	else if (g_engine->m_inputSystem->WasKeyJustPressed(' ') && m_keyboardJoined)
	{
		/*m_players[0]->m_color = Rgba8::White(255);*/
		m_nextState = GAMEPLAY_MODE;
		m_currentMap->InitializePlayers();
		g_engine->m_audioSystem->StopSound(m_music);
		SoundID newMusic = g_engine->m_audioSystem->CreateOrGetSound(g_gameConfigBlackboard.GetValue("gameMusic", ""));
		SoundID musicLoop = g_engine->m_audioSystem->CreateOrGetSound(g_gameConfigBlackboard.GetValue("gameLoopMusic", ""));
		g_musicManager->m_music = g_engine->m_audioSystem->StartSound(newMusic, false, .3f);

		unsigned long long loopLength = g_engine->m_audioSystem->GetSoundLength(newMusic);
		float totalLength = (float)loopLength / 48000.f;
		totalLength -= .1f;
		g_musicManager->m_nextTrack = g_engine->m_audioSystem->StartSoundOnDelay(musicLoop, totalLength, false, .3f);
		g_engine->m_audioSystem->SetNumListeners((int)m_players.size());
		SoundID clickSound = g_engine->m_audioSystem->CreateOrGetSound(g_gameConfigBlackboard.GetValue("buttonClickSound", ""));
		g_engine->m_audioSystem->StartSound(clickSound, false, .2f);
	}

	if (controller.WasButtonJustPressed(XboxButtonID::START) && !m_controllerJoined)
	{
		Player* player = new Player(this, m_currentMap);
		SoundID clickSound = g_engine->m_audioSystem->CreateOrGetSound(g_gameConfigBlackboard.GetValue("buttonClickSound", ""));
		g_engine->m_audioSystem->StartSound(clickSound);
		if (m_keyboardJoined)
		{
			player->m_playerIndex = 1;

		}
		else
		{
			player->m_playerIndex = 0;
		}
		player->m_controllerIndex = controller.GetControllerID();
		m_players.push_back(player);
		m_controllerJoined = true;
	}
	else if (controller.WasButtonJustPressed(XboxButtonID::START) && m_controllerJoined)
	{
		m_nextState = GAMEPLAY_MODE;
		m_currentMap->InitializePlayers();
		g_engine->m_audioSystem->StopSound(m_music);
		SoundID newMusic = g_engine->m_audioSystem->CreateOrGetSound(g_gameConfigBlackboard.GetValue("gameMusic", ""));
		g_musicManager->m_music = g_engine->m_audioSystem->StartSound(newMusic, false, .3f);
		SoundID musicLoop = g_engine->m_audioSystem->CreateOrGetSound(g_gameConfigBlackboard.GetValue("gameLoopMusic", ""));
		g_musicManager->m_music = g_engine->m_audioSystem->StartSound(newMusic, false, .3f);

		unsigned long long loopLength = g_engine->m_audioSystem->GetSoundLength(musicLoop);
		float totalLength = (float)loopLength / 48000.f;
		g_musicManager->m_nextTrack = g_engine->m_audioSystem->StartSoundOnDelay(musicLoop, totalLength, false, .3f);
		g_engine->m_audioSystem->SetNumListeners((int)m_players.size());
		SoundID clickSound = g_engine->m_audioSystem->CreateOrGetSound(g_gameConfigBlackboard.GetValue("buttonClickSound", ""));
		g_engine->m_audioSystem->StartSound(clickSound);


	}
}

void Game::UpdateLevelSelect()
{
	if (g_engine->m_inputSystem->WasKeyJustPressed('D'))
	{
		m_rightIsPressed = true;
		if (m_currentlySelectedLevel == 0)
		{
			m_currentlySelectedLevel = 1;
		}
	}
	if (g_engine->m_inputSystem->WasKeyJustPressed('A'))
	{
		m_leftIsPressed = true;
		if (m_currentlySelectedLevel == 1)
		{
			m_currentlySelectedLevel = 0;
		}
	}

	if (g_engine->m_inputSystem->IsKeyDown('W'))
	{
		m_framesWHeldFor++;
	}

	if (g_engine->m_inputSystem->WasKeyJustPressed(' '))
	{
		if (m_framesWHeldFor < 300)
		{
			if (m_currentlySelectedLevel == 0)
			{
				for (int mapDefIndex = 0; mapDefIndex < (int)m_loadedMaps.size(); ++mapDefIndex)
				{
					std::string name = "EndlessMap";
					if (m_loadedMaps[mapDefIndex]->m_mapDefinition.m_name == name)
					{
						m_currentMap = m_loadedMaps[mapDefIndex];
						break;
					}
				}
				m_isEndlessMode = true;

			}
			if (m_currentlySelectedLevel == 1)
			{
				for (int mapDefIndex = 0; mapDefIndex < (int)m_loadedMaps.size(); ++mapDefIndex)
				{
					std::string name = "TestCustom";
					if (m_loadedMaps[mapDefIndex]->m_mapDefinition.m_name == name)
					{
						m_currentMap = m_loadedMaps[mapDefIndex];
						break;
					}
				}
				m_isEndlessMode = false;
			}
		}
		else
		{
			for (int mapDefIndex = 0; mapDefIndex < (int)m_loadedMaps.size(); ++mapDefIndex)
			{
				std::string name = "SecretMap";
				if (m_loadedMaps[mapDefIndex]->m_mapDefinition.m_name == name)
				{
					m_currentMap = m_loadedMaps[mapDefIndex];
					m_gameClock->Pause();
					break;
				}
			}
			
		}
 		
 		g_musicManager->m_gameBPM = m_currentMap->m_mapDefinition.m_musicData.m_bpm;
		g_musicManager->m_offset = m_currentMap->m_mapDefinition.m_musicData.m_offset;
		
		Player* player = new Player(this, m_currentMap);
		player->m_playerIndex = 0;
		player->m_controllerIndex = -1;
		m_keyboardJoined = true;
		m_players.push_back(player);
		m_currentMap->InitializePlayers();
		g_engine->m_audioSystem->StopSound(m_music);
		SoundID newMusic = g_engine->m_audioSystem->CreateOrGetSound(m_currentMap->m_mapDefinition.m_musicData.m_musicIntroPath);
		g_musicManager->m_music = g_engine->m_audioSystem->StartSound(newMusic, false, .3f);
		if (m_isEndlessMode)
		{
			SoundID musicLoop = g_engine->m_audioSystem->CreateOrGetSound(m_currentMap->m_mapDefinition.m_musicData.m_musicLoopPath);
			

			unsigned long long loopLength = g_engine->m_audioSystem->GetSoundLength(newMusic);
			float totalLength = (float)loopLength / 48000.f;
			totalLength -= .1f;
			g_musicManager->m_nextTrack = g_engine->m_audioSystem->StartSoundOnDelay(musicLoop, totalLength, false, .3f);
		}
		
		g_engine->m_audioSystem->SetNumListeners((int)m_players.size());
		SoundID clickSound = g_engine->m_audioSystem->CreateOrGetSound(g_gameConfigBlackboard.GetValue("buttonClickSound", ""));
		g_engine->m_audioSystem->StartSound(clickSound, false, .2f);
		m_nextState = GAMEPLAY_MODE;
	}
}

void Game::Render() const
{
	if (m_currentState == ATTRACT_MODE)
	{
		RenderAttractMode();
		return;
	}

	if (m_currentState == LOBBY_MODE)
	{
		RenderLobbyMode();
		return;
	}
	if (m_currentState == LEVEL_SELECT_MODE)
	{
		RenderLevelSelect();
		return;
	}
	if (m_currentState == GAME_OVER_SCREEN || m_currentState == VICTORY_SCREEN)
	{
		RenderEndScreen();
		return;
	}

	if (g_theApp->m_isPaused) {
		RenderPauseScreen();
	}

	if (m_renderingDebug)
	{
		DebugRender();
	}

// 	DebugDrawRing(Vec2(50, 50), 20.f, 5.f, Rgba8::Cyan(255));
// 	DebugDrawRing(Vec2(150, 50), 20.f, 5.f, Rgba8::Orange(255));

	
	g_engine->m_renderer->SetRasterizerMode(RasterizerMode::SOLID_CULL_BACK);

	g_engine->m_renderer->SetLightConsts(m_sunDirection.GetNormalized(), m_sunIntensity, m_ambientIntensity);
	
	m_currentMap->RenderTiles();
	m_currentMap->RenderActors();

	RenderHUD();
}


void Game::DebugRender() const
{

}

void Game::RenderAttractMode() const
{
	g_engine->m_renderer->BeginCamera(*m_uiCamera);

	std::vector<Vertex> textVerts;
	m_testFont->AddVertsForText2D(textVerts, Vec2(550.f, 100.f), 40.f, "Attract Mode", Rgba8::White(255));
	m_testFont->AddVertsForText2D(textVerts, Vec2(440.f, 700.f), 60.f, "Doomenstein", Rgba8::Orange(255));
	g_engine->m_renderer->SetBlendMode(BlendMode::ALPHA);
	g_engine->m_renderer->BindTexture(&m_testFont->GetTexture());
	g_engine->m_renderer->DrawVertexArray((int) textVerts.size(), textVerts.data());
	g_engine->m_renderer->BindTexture(nullptr);

	g_engine->m_renderer->EndCamera(*m_uiCamera);

}

void Game::RenderLobbyMode() const
{
	g_engine->m_renderer->BeginCamera(*m_uiCamera);

	std::vector<Vertex> textVerts;

	if (m_keyboardJoined && !m_controllerJoined)
	{
		m_testFont->AddVertsForText2D(textVerts, Vec2(400.f, 400.f), 30.f, "Player 1 Joined on Keyboard!");
	}
	if (!m_keyboardJoined && m_controllerJoined)
	{
		m_testFont->AddVertsForText2D(textVerts, Vec2(400.f, 400.f), 30.f, "Player 1 Joined on Controller!");
	}
	if (m_keyboardJoined && m_controllerJoined)
	{
		int controllerPlayer = m_players[0]->m_playerIndex + 1;
		int keyboardPlayer = m_players[1]->m_playerIndex + 1;
		if (m_players[0]->m_controllerIndex == -1)
		{
			int temp = controllerPlayer;
			controllerPlayer = keyboardPlayer;
			keyboardPlayer = temp;
		}

		std::string controllerText = "Player " + std::to_string(controllerPlayer) + " Joined on Controller!";
		std::string keyboardText = "Player " + std::to_string(keyboardPlayer) + " Joined on Keyboard!";
		m_testFont->AddVertsForText2D(textVerts, Vec2(400.f, 600.f), 30.f, keyboardText);
		m_testFont->AddVertsForText2D(textVerts, Vec2(400.f, 300.f), 30.f, controllerText);
	}

	m_testFont->AddVertsForText2D(textVerts, Vec2(300.f, 100.f), 30.f, "Press Space to Join on keyboard");
	m_testFont->AddVertsForText2D(textVerts, Vec2(350.f, 50.f), 25.f, "Press Start to Join on Controller");
	m_testFont->AddVertsForText2D(textVerts, Vec2(500.f, 10.f), 20.f, "Press ESC or Back to Quit");
	
	g_engine->m_renderer->BindTexture(&m_testFont->GetTexture());
	g_engine->m_renderer->SetBlendMode(BlendMode::ALPHA); 
	g_engine->m_renderer->DrawVertexArray((int)textVerts.size(), textVerts.data());
	
}

void Game::RenderLevelSelect() const
{
	std::vector<Vertex> textVerts;

	Rgba8 endlessColor;
	Rgba8 singleSongColor;
	
	if (m_currentlySelectedLevel == 0)
	{
		endlessColor = Rgba8::Blue(255);
		singleSongColor = Rgba8::White(255);
	}
	if (m_currentlySelectedLevel == 1)
	{
		endlessColor = Rgba8::White(255);
		singleSongColor = Rgba8::Blue(255);
	}
	m_testFont->AddVertsForText2D(textVerts, Vec2(100.f, 400.f), 40.f, "Endless Mode", endlessColor);
	m_testFont->AddVertsForText2D(textVerts, Vec2(1000.f, 400.f), 40.f, "Arcade Mode", singleSongColor);

	g_engine->m_renderer->BindTexture(&m_testFont->GetTexture());
	g_engine->m_renderer->DrawVertexArray((int)textVerts.size(), textVerts.data());
}

void Game::UpdateEndScreen()
{
	if (g_engine->m_inputSystem->WasKeyJustPressed(' '))
	{
		m_isGameOver = true;
		g_musicManager->StopMusic();
		g_musicManager->m_currentTrack = &g_musicManager->m_music;
	}
}

void Game::RenderEndScreen() const
{
	g_engine->m_renderer->BeginCamera(*m_uiCamera);

	if (m_currentMap->m_mapDefinition.m_name == "SecretMap")
	{
		std::vector<Vertex> uiVerts;
		AddVertsForAABB2(uiVerts, Vec2(0.f, 0.f), Vec2(SCREEN_SIZE_X, SCREEN_SIZE_Y), Rgba8::White(255), AABB2::ZERO_TO_ONE);

		g_engine->m_renderer->BindTexture(g_engine->m_renderer->CreateOrGetTextureFromFile("Data/Images/DoomSkybox.png"));
		g_engine->m_renderer->DrawVertexArray((int)uiVerts.size(), uiVerts.data());

		std::vector<Vertex> textVerts;
		m_testFont->AddVertsForTextInBox2D(textVerts, "Fuck you Ahad", AABB2(350.f, 600.f, 1250.f, 700.f), 80.f, Rgba8::White(255), 1.f, Vec2(0.5f, 0.5f), TextBoxMode::OVERRUN);

		g_engine->m_renderer->BindTexture(&m_testFont->GetTexture());
		g_engine->m_renderer->DrawVertexArray((int)textVerts.size(), textVerts.data(), g_engine->m_renderer->GetDefaultVBO());
	}
	else
	{
		std::vector<Vertex> uiVerts;
		AddVertsForAABB2(uiVerts, Vec2(0.f, 0.f), Vec2(SCREEN_SIZE_X, SCREEN_SIZE_Y), Rgba8::White(255), AABB2::ZERO_TO_ONE);

		g_engine->m_renderer->BindTexture(g_engine->m_renderer->CreateOrGetTextureFromFile("Data/Images/DoomSkybox.png"));
		g_engine->m_renderer->DrawVertexArray((int)uiVerts.size(), uiVerts.data());

		std::vector<Vertex> textVerts;
		m_testFont->AddVertsForTextInBox2D(textVerts, "Game Over!", AABB2(350.f, 600.f, 1250.f, 700.f), 80.f, Rgba8::White(255), 1.f, Vec2(0.5f, 0.5f), TextBoxMode::OVERRUN);
		m_testFont->AddVertsForTextInBox2D(textVerts, "Score: " + std::to_string(m_players[0]->score), AABB2(Vec2(700.f, 400.f), Vec2(900.f, 500.f)), 40.f, Rgba8::White(255), 1.f, Vec2(.5f, .5f), TextBoxMode::OVERRUN);
		m_testFont->AddVertsForTextInBox2D(textVerts, "Press Space to Go Back To Main Menu", AABB2(Vec2(700.f, 100.f), Vec2(900.f, 200.f)), 40.f, Rgba8::White(255), 1.f, Vec2(.5f, .5f), TextBoxMode::OVERRUN);
		g_engine->m_renderer->BindTexture(&m_testFont->GetTexture());
		g_engine->m_renderer->DrawVertexArray((int)textVerts.size(), textVerts.data(), g_engine->m_renderer->GetDefaultVBO());
	}


	g_engine->m_renderer->EndCamera(*m_uiCamera);
}

void Game::RenderPauseScreen() const
{
	g_engine->m_renderer->BeginCamera(*m_uiCamera);
	g_engine->m_renderer->EndCamera(*m_uiCamera);
}

void Game::RenderGrid() const
{
	
}

void Game::RenderHUD() const
{
	g_engine->m_renderer->BeginCamera(*m_uiCamera);

	std::vector<Vertex> screenMessageVerts;
	
	DebugRenderScreen(*m_uiCamera);

	g_engine->m_renderer->EndCamera(*m_uiCamera);

	for (int playerNum = 0; playerNum < (int)m_players.size(); ++playerNum)
	{
		m_players[playerNum]->Render();
		if (m_currentMap->m_sinistar != nullptr)
		{
			m_currentMap->m_sinistar->Render();
		}
	}

}

void Game::PlaySound(SoundID sound)
{
	g_engine->m_audioSystem->StartSound(sound, false, 1.f);
}

void Game::PlayDelayedSound(SoundID sound, float delaySeconds)
{
	
	g_engine->m_audioSystem->StartSoundOnDelay(sound, delaySeconds, true, 1.f);
}

bool Game::Command_SetSunPosition(EventArgs& args)
{
	std::string newPos = args.GetValue("pos", "");
	Vec3 posVector;
	posVector.SetFromText(newPos.c_str());
	g_engine->m_renderer->SetLightConsts(posVector, .45f, .6f);
	return true;
}

void Game::UpdateCamera()
{
	m_uiCamera->SetOrthoView(Vec2(0.f, 0.f), Vec2(SCREEN_SIZE_X, SCREEN_SIZE_Y));	
}

void Game::UpdateInput()
{
	if (g_engine->m_inputSystem->WasKeyJustPressed(KEYCODE_F2))
	{
		m_sunDirection.x -= 1.f;
		DebugAddMessage("Changed Sun X Direction to " + std::to_string(m_sunDirection.x), 2.f, Rgba8::White(255), Rgba8::White(0));
	}
	if (g_engine->m_inputSystem->WasKeyJustPressed(KEYCODE_F3))
	{
		m_sunDirection.x += 1.f;
		DebugAddMessage("Changed Sun X Direction to " + std::to_string(m_sunDirection.x), 2.f, Rgba8::White(255), Rgba8::White(0));
	}
	if (g_engine->m_inputSystem->WasKeyJustPressed(KEYCODE_F4))
	{
		m_sunDirection.y -= 1.f;
		DebugAddMessage("Changed Sun Y Direction to " + std::to_string(m_sunDirection.y), 2.f, Rgba8::White(255), Rgba8::White(0));
	}
	if (g_engine->m_inputSystem->WasKeyJustPressed(KEYCODE_F5))
	{
		m_sunDirection.y += 1.f;
		DebugAddMessage("Changed Sun X Direction to " + std::to_string(m_sunDirection.y), 2.f, Rgba8::White(255), Rgba8::White(0));
	}
	if (g_engine->m_inputSystem->WasKeyJustPressed(KEYCODE_F6))
	{
		m_sunIntensity -= .05f;
		m_sunIntensity = GetClamped(m_sunIntensity, 0.f, 1.f);
		DebugAddMessage("Changed Sun Intensity to " + std::to_string(m_sunIntensity), 2.f, Rgba8::White(255), Rgba8::White(0));
	}
	if (g_engine->m_inputSystem->WasKeyJustPressed(KEYCODE_F7))
	{
		m_sunIntensity += .05f;
		m_sunIntensity = GetClamped(m_sunIntensity, 0.f, 1.f);
		DebugAddMessage("Changed Sun Intensity to " + std::to_string(m_sunIntensity), 2.f, Rgba8::White(255), Rgba8::White(0));
	}
	if (g_engine->m_inputSystem->WasKeyJustPressed(KEYCODE_F8))
	{
		m_ambientIntensity -= .05f;
		m_ambientIntensity = GetClamped(m_ambientIntensity, 0.f, 1.f);
		DebugAddMessage("Changed Ambient Intensity to " + std::to_string(m_ambientIntensity), 2.f, Rgba8::White(255), Rgba8::White(0));
	}
	if (g_engine->m_inputSystem->WasKeyJustPressed(KEYCODE_F9))
	{
		m_ambientIntensity += .05f;
		m_ambientIntensity = GetClamped(m_ambientIntensity, 0.f, 1.f);
		DebugAddMessage("Changed Ambient Intensity to " + std::to_string(m_ambientIntensity), 2.f, Rgba8::White(255), Rgba8::White(0));
	}
}

void Game::UpdateController()
{
	XboxController const& controller = g_engine->m_inputSystem->GetController(0);
	UNUSED(controller);
}

void Game::KillAllEntities()
{

}

void Game::DeleteGarbageEntities()
{

}