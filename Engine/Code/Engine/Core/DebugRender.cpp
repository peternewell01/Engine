#include "Engine/Core/DebugRender.hpp"
#include "Engine/Renderer/Texture.hpp"
#include "Engine/Core/Clock.hpp"
#include "Engine/Core/VertexUtils.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Renderer/Camera.hpp"
#include "Engine/Core/Timer.hpp"

struct DebugShape
{
	Timer* m_timer = nullptr;
	float m_lifeTime = 0.f;
	std::vector<Vertex> m_vertexes;
	Texture* m_texture = nullptr;
	Rgba8 m_color = Rgba8::White(255);
	Rgba8 m_endColor = Rgba8::White(255);
	DebugRenderMode m_renderMode = DebugRenderMode::USE_DEPTH;
	bool m_isVisible = true;
};

struct DebugText
{
	float m_lifeTime = 0.f;
	std::vector<Vertex> m_vertexes;
	Rgba8 m_color = Rgba8::White(255);
	Rgba8 m_endColor = Rgba8::White(255);
	bool m_isWorldText = false;
	bool m_isBillboard = false;
	bool m_isVisible = true;
	Vec3 origin;
	Timer* m_timer = nullptr;
	DebugRenderMode m_renderMode = DebugRenderMode::USE_DEPTH;
};

std::vector<DebugShape> g_shapeVector;
std::vector<DebugShape> g_wireFrameVector;
std::vector<DebugText> g_textVector;
std::vector<DebugText> g_messages;

BitmapFont* g_font = nullptr;
bool g_isVisible = true;

void DebugRenderSystemStartup(DebugRenderConfig const& config)
{
	std::string fontFilenameWithoutExtension = config.m_fontPath;
	fontFilenameWithoutExtension.append(config.m_fontName.c_str());
	g_font = g_engine->m_renderer->CreateOrGetFontFromFile(fontFilenameWithoutExtension.c_str());

	SubscribeEventCallbackFunction("Clear", Command_DebugRenderClear);
	SubscribeEventCallbackFunction("Toggle", Command_DebugRenderToggle);
}

void DebugRenderSystemShutdown()
{
}

void DebugRenderSetVisible()
{
	for (int shapeIndex = 0; shapeIndex < (int)g_shapeVector.size(); ++shapeIndex)
	{
		g_shapeVector[shapeIndex].m_isVisible = true;
	}
	for (int shapeIndex = 0; shapeIndex < (int)g_wireFrameVector.size(); ++shapeIndex)
	{
		g_wireFrameVector[shapeIndex].m_isVisible = true;
	}
	for (int textIndex = 0; textIndex < (int)g_textVector.size(); ++textIndex)
	{
		g_textVector[textIndex].m_isVisible = true;
	}
	for (int textIndex = 0; textIndex < (int)g_messages.size(); ++textIndex)
	{
		g_messages[textIndex].m_isVisible = true;
	}
	g_isVisible = true;
}

void DebugRenderSetHidden()
{
	for (int shapeIndex = 0; shapeIndex < (int)g_shapeVector.size(); ++shapeIndex)
	{
		g_shapeVector[shapeIndex].m_isVisible = false;
	}
	for (int shapeIndex = 0; shapeIndex < (int)g_wireFrameVector.size(); ++shapeIndex)
	{
		g_wireFrameVector[shapeIndex].m_isVisible = false;
	}
	for (int textIndex = 0; textIndex < (int)g_textVector.size(); ++textIndex)
	{
		g_textVector[textIndex].m_isVisible = false;
	}
	for (int textIndex = 0; textIndex < (int)g_messages.size(); ++textIndex)
	{
		g_messages[textIndex].m_isVisible = false;
	}
	g_isVisible = false;
}

void DebugRenderClear()
{
	g_shapeVector.clear();
	g_messages.clear();
	g_wireFrameVector.clear();
	g_textVector.clear();
}

void DebugRenderBeginFrame()
{
	std::vector<int> indicesToErase;
	for (int shapeIndex = 0; shapeIndex < (int)g_shapeVector.size(); ++shapeIndex)
	{
		
		for (int vertIndex = 0; vertIndex < (int)g_shapeVector[shapeIndex].m_vertexes.size(); ++vertIndex)
		{
			g_shapeVector[shapeIndex].m_vertexes[vertIndex].m_color = Interpolate(g_shapeVector[shapeIndex].m_color, g_shapeVector[shapeIndex].m_endColor, (float)g_shapeVector[shapeIndex].m_timer->GetElapsedFraction());
		}
		g_shapeVector[shapeIndex].m_isVisible = g_isVisible;
		if (g_shapeVector[shapeIndex].m_timer->HasPeriodElapsed())
		{	
			indicesToErase.push_back(shapeIndex);
		}


	}

	for (int index = (int)indicesToErase.size() - 1; index >= 0; --index)
	{
		g_shapeVector.erase(g_shapeVector.begin() + indicesToErase[index]);
	}
	
	for (int shapeIndex = 0; shapeIndex < (int)g_wireFrameVector.size(); ++shapeIndex)
	{
		
		for (int vertIndex = 0; vertIndex < (int)g_wireFrameVector[shapeIndex].m_vertexes.size(); ++vertIndex)
		{
			g_wireFrameVector[shapeIndex].m_vertexes[vertIndex].m_color = Interpolate(g_wireFrameVector[shapeIndex].m_color, g_wireFrameVector[shapeIndex].m_endColor, (float)g_wireFrameVector[shapeIndex].m_timer->GetElapsedFraction());
		}
		g_wireFrameVector[shapeIndex].m_isVisible = g_isVisible;
		if (g_wireFrameVector[shapeIndex].m_timer->HasPeriodElapsed())
		{
			g_wireFrameVector.erase(g_wireFrameVector.begin() + shapeIndex);
		}


	}
	for (int textIndex = 0; textIndex < (int)g_textVector.size(); ++textIndex)
	{
		
		for (int vertIndex = 0; vertIndex < (int)g_textVector[textIndex].m_vertexes.size(); ++vertIndex)
		{
			g_textVector[textIndex].m_vertexes[vertIndex].m_color = Interpolate(g_textVector[textIndex].m_color, g_textVector[textIndex].m_endColor, (float)g_textVector[textIndex].m_timer->GetElapsedFraction());
		}
		g_textVector[textIndex].m_isVisible = g_isVisible;
		if (g_textVector[textIndex].m_timer->HasPeriodElapsed())
		{
			delete g_textVector[textIndex].m_timer;
			g_textVector[textIndex].m_timer = nullptr;
			g_textVector.erase(g_textVector.begin() + textIndex);
		}
	}

	for (int textIndex = 0; textIndex < (int)g_messages.size(); ++textIndex)
	{
		
		for (int vertIndex = 0; vertIndex < (int)g_messages[textIndex].m_vertexes.size(); ++vertIndex)
		{
			g_messages[textIndex].m_vertexes[vertIndex].m_color = Interpolate(g_messages[textIndex].m_color, g_messages[textIndex].m_endColor, (float)g_messages[textIndex].m_timer->GetElapsedFraction());
		}
		g_messages[textIndex].m_isVisible = g_isVisible;
		if (g_messages[textIndex].m_timer->HasPeriodElapsed())
		{
			delete g_messages[textIndex].m_timer;
			g_messages[textIndex].m_timer = nullptr;
			g_messages.erase(g_messages.begin() + textIndex);
		}
	}
}

void DebugRenderWorld(Camera const& camera)
{
	g_engine->m_renderer->BeginCamera(camera);

	std::vector<Vertex> shapeVerts;
	std::vector<Vertex> wireFrameVerts;
	std::vector<Vertex> textVerts;
	std::vector<Vertex> xRayVerts;
	std::vector<Vertex> alwaysVerts;

	for (int shapeIndex = 0; shapeIndex < (int)g_shapeVector.size(); ++shapeIndex)
	{
		if (g_shapeVector[shapeIndex].m_isVisible)
		{
			for (int vertIndex = 0; vertIndex < (int)g_shapeVector[shapeIndex].m_vertexes.size(); ++vertIndex)
			{
				if (g_shapeVector[shapeIndex].m_renderMode == DebugRenderMode::ALWAYS)
				{
					alwaysVerts.push_back(g_shapeVector[shapeIndex].m_vertexes[vertIndex]);
				}
				if (g_shapeVector[shapeIndex].m_renderMode == DebugRenderMode::X_RAY)
				{
					xRayVerts.push_back(g_shapeVector[shapeIndex].m_vertexes[vertIndex]);
				}
				if (g_shapeVector[shapeIndex].m_renderMode == DebugRenderMode::USE_DEPTH)
				{
					shapeVerts.push_back(g_shapeVector[shapeIndex].m_vertexes[vertIndex]);
				}
				
			}
		}
	}

	for (int shapeIndex = 0; shapeIndex < (int)g_wireFrameVector.size(); ++shapeIndex)
	{
		if (g_wireFrameVector[shapeIndex].m_isVisible)
		{
			for (int vertIndex = 0; vertIndex < (int)g_wireFrameVector[shapeIndex].m_vertexes.size(); ++vertIndex)
			{
				wireFrameVerts.push_back(g_wireFrameVector[shapeIndex].m_vertexes[vertIndex]);
			}
		}
	}

	for (int textIndex = 0; textIndex < (int)g_textVector.size(); ++textIndex)
	{
		if (g_textVector[textIndex].m_isWorldText)
		{
			if (g_textVector[textIndex].m_isVisible)
			{
				if (g_textVector[textIndex].m_isBillboard)
				{
					Mat44 camTransform = Mat44::MakeTranslation3D(camera.GetPosition());
					camTransform.Append(camera.GetOrientation().GetAsMatrix_IFwd_JLeft_KUp());
					Mat44 billboard = GetBillboardTransform(BillboardType::FULL_OPPOSING, camTransform, g_textVector[textIndex].origin);
					

					std::vector<Vertex> tempTextVerts;
					for (int vertIndex = 0; vertIndex < (int)g_textVector[textIndex].m_vertexes.size(); ++vertIndex)
					{
						tempTextVerts.push_back(g_textVector[textIndex].m_vertexes[vertIndex]);
					}

					TransformVertexArray3D(tempTextVerts, billboard);

					for (int vertIndex = 0; vertIndex < (int)tempTextVerts.size(); ++vertIndex)
					{
						textVerts.push_back(tempTextVerts[vertIndex]);
					}
				}
				else
				{
					for (int vertIndex = 0; vertIndex < (int)g_textVector[textIndex].m_vertexes.size(); ++vertIndex)
					{
						textVerts.push_back(g_textVector[textIndex].m_vertexes[vertIndex]);
					}
				}
			}
		}
	}

	g_engine->m_renderer->SetRasterizerMode(RasterizerMode::SOLID_CULL_BACK);
	g_engine->m_renderer->SetBlendMode(BlendMode::ALPHA);
	g_engine->m_renderer->SetDepthMode(DepthMode::READ_WRITE_LESS_EQUAL);
	g_engine->m_renderer->BindTexture(nullptr);
	g_engine->m_renderer->BindTexture(nullptr, 1);
	g_engine->m_renderer->BindShader(nullptr);
	g_engine->m_renderer->DrawVertexArray((int)shapeVerts.size(), shapeVerts.data());

	g_engine->m_renderer->SetRasterizerMode(RasterizerMode::WIREFRAME_CULL_NONE);
	g_engine->m_renderer->SetBlendMode(BlendMode::ALPHA);
	g_engine->m_renderer->SetDepthMode(DepthMode::READ_WRITE_LESS_EQUAL);
	g_engine->m_renderer->BindTexture(nullptr);
	g_engine->m_renderer->BindTexture(nullptr, 1);
	g_engine->m_renderer->DrawVertexArray((int)wireFrameVerts.size(), wireFrameVerts.data());

	g_engine->m_renderer->SetRasterizerMode(RasterizerMode::SOLID_CULL_NONE);
	g_engine->m_renderer->SetBlendMode(BlendMode::ALPHA);
	g_engine->m_renderer->SetDepthMode(DepthMode::READ_WRITE_LESS_EQUAL);
	g_engine->m_renderer->BindTexture(&g_font->GetTexture());
	g_engine->m_renderer->BindTexture(nullptr, 1);
	g_engine->m_renderer->DrawVertexArray((int)textVerts.size(), textVerts.data());

	g_engine->m_renderer->SetRasterizerMode(RasterizerMode::SOLID_CULL_BACK);
	g_engine->m_renderer->SetBlendMode(BlendMode::ALPHA);
	g_engine->m_renderer->SetDepthMode(DepthMode::DISABLE);
	g_engine->m_renderer->BindTexture(nullptr);
	g_engine->m_renderer->BindTexture(nullptr, 1);
	g_engine->m_renderer->DrawVertexArray((int)alwaysVerts.size(), alwaysVerts.data());

	g_engine->m_renderer->SetRasterizerMode(RasterizerMode::SOLID_CULL_BACK);
	g_engine->m_renderer->SetBlendMode(BlendMode::ALPHA);
	g_engine->m_renderer->SetDepthMode(DepthMode::READ_ONLY_ALWAYS);
	g_engine->m_renderer->BindTexture(nullptr);
	g_engine->m_renderer->BindTexture(nullptr, 1);
	g_engine->m_renderer->DrawVertexArray((int)xRayVerts.size(), xRayVerts.data());

	g_engine->m_renderer->SetRasterizerMode(RasterizerMode::SOLID_CULL_BACK);
	g_engine->m_renderer->SetBlendMode(BlendMode::OPAQUE);
	g_engine->m_renderer->SetDepthMode(DepthMode::READ_WRITE_LESS_EQUAL);
	g_engine->m_renderer->BindTexture(nullptr);
	g_engine->m_renderer->BindTexture(nullptr, 1);
	g_engine->m_renderer->DrawVertexArray((int)xRayVerts.size(), xRayVerts.data());
	

	



	g_engine->m_renderer->EndCamera(camera);
}

void DebugRenderScreen(Camera const& camera)
{
	g_engine->m_renderer->BeginCamera(camera);

	std::vector<Vertex> textVerts;

	for (int textIndex = 0; textIndex < (int)g_textVector.size(); ++textIndex)
	{
		if (g_isVisible)
		{
			if (!g_textVector[textIndex].m_isWorldText)
			{
				for (int vertIndex = 0; vertIndex < (int)g_textVector[textIndex].m_vertexes.size(); ++vertIndex)
				{
					textVerts.push_back(g_textVector[textIndex].m_vertexes[vertIndex]);
				}
			}
		}	
	}

	for (int textIndex = 0; textIndex < (int)g_messages.size(); ++textIndex)
	{
		if (g_isVisible)
		{
			if (!g_messages[textIndex].m_isWorldText)
			{	
				std::vector<Vertex> tempTextVerts;
				for (int vertIndex = 0; vertIndex < (int)g_messages[textIndex].m_vertexes.size(); ++vertIndex)
				{
					tempTextVerts.push_back(g_messages[textIndex].m_vertexes[vertIndex]);
				}

				TransformVertexArrayXY3D((int)tempTextVerts.size(), &tempTextVerts[0], 1.f, 0.f, Vec2(0.1f, camera.GetOrthoTopRight().y - (10 + (textIndex * 10.f))));

				for (int vertIndex = 0; vertIndex < (int)g_messages[textIndex].m_vertexes.size(); ++vertIndex)
				{
					textVerts.push_back(tempTextVerts[vertIndex]);
				}
			}
		}
	}

	g_engine->m_renderer->SetRasterizerMode(RasterizerMode::SOLID_CULL_NONE);
	g_engine->m_renderer->SetBlendMode(BlendMode::OPAQUE);
	g_engine->m_renderer->BindTexture(&g_font->GetTexture());
	g_engine->m_renderer->DrawVertexArray((int)textVerts.size(), textVerts.data());

	g_engine->m_renderer->EndCamera(camera);
}

void DebugRenderEndFrame()
{
}

void DebugAddWorldSphere(Vec3 const& center, float radius, float duration, Rgba8 const& color, Rgba8 const& endColor, DebugRenderMode mode)
{
	DebugShape sphere;
	AddVertsForSphere(sphere.m_vertexes, center, radius, color);
	sphere.m_color = color;
	sphere.m_endColor = endColor;
	sphere.m_renderMode = mode;
	sphere.m_isVisible = true;
	sphere.m_lifeTime = duration;
	sphere.m_timer = new Timer(duration, &Clock::GetSystemClock());
	if (duration > -1.f)
	{
		sphere.m_timer->Start();
	}

	g_shapeVector.push_back(sphere);
}

void DebugAddWorldWireSphere(Vec3 const& center, float radius, float duration, Rgba8 const& color, Rgba8 const& endColor, DebugRenderMode mode)
{
	DebugShape sphere;
	AddVertsForSphere(sphere.m_vertexes, center, radius, color);
	sphere.m_color = color;
	sphere.m_endColor = endColor;
	sphere.m_renderMode = mode;
	sphere.m_isVisible = true;
	sphere.m_lifeTime = duration;
	sphere.m_timer = new Timer(duration, &Clock::GetSystemClock());
	if (duration > -1.f)
	{
		sphere.m_timer->Start();
	}

	g_wireFrameVector.push_back(sphere);
}

void DebugAddWorldCylinder(Vec3 const& start, Vec3 const& end, float radius, float duration, Rgba8 const& color, Rgba8 const& endColor, DebugRenderMode mode)
{
	DebugShape cylinder;
	AddVertsForCylinder3D(cylinder.m_vertexes, start, end, radius, color);
	cylinder.m_color = color;
	cylinder.m_endColor = endColor;
	cylinder.m_isVisible = true;
	cylinder.m_lifeTime = duration;
	cylinder.m_renderMode = mode;
	cylinder.m_timer = new Timer(duration, &Clock::GetSystemClock());
	if (duration > -1.f)
	{
		cylinder.m_timer->Start();
	}

	g_shapeVector.push_back(cylinder);
}

void DebugAddWorldWireCylinder(Vec3 const& start, Vec3 const& end, float radius, float duration, Rgba8 const& color, Rgba8 const& endColor, DebugRenderMode mode)
{
	DebugShape cylinder;
	AddVertsForCylinder3D(cylinder.m_vertexes, start, end, radius, color);
	cylinder.m_color = color;
	cylinder.m_endColor = endColor;
	cylinder.m_isVisible = true;
	cylinder.m_lifeTime = duration;
	cylinder.m_renderMode = mode;
	cylinder.m_timer = new Timer(duration, &Clock::GetSystemClock());
	if (duration > -1.f)
	{
		cylinder.m_timer->Start();
	}

	g_wireFrameVector.push_back(cylinder);
}

void DebugAddWorldArrow(Vec3 const& start, Vec3 const& end, float radius, float duration, Rgba8 const& color, Rgba8 const& endColor, DebugRenderMode mode)
{
	DebugShape arrow;
	AddVertsForArrow3D(arrow.m_vertexes, start, end, radius, color);
	arrow.m_color = color;
	arrow.m_endColor = endColor;
	arrow.m_isVisible = true;
	arrow.m_lifeTime = duration;
	arrow.m_renderMode = mode;
	arrow.m_timer = new Timer(duration, &Clock::GetSystemClock());
	if (duration > -1.f)
	{
		arrow.m_timer->Start();
	}

	g_shapeVector.push_back(arrow);
}

void DebugAddWorldWireArrow(Vec3 const& start, Vec3 const& end, float radius, float duration, Rgba8 const& color, Rgba8 const& endColor, DebugRenderMode mode)
{
	DebugShape arrow;
	AddVertsForArrow3D(arrow.m_vertexes, start, end, radius, color);
	arrow.m_color = color;
	arrow.m_endColor = endColor;
	arrow.m_isVisible = true;
	arrow.m_lifeTime = duration;
	arrow.m_renderMode = mode;
	arrow.m_timer = new Timer(duration, &Clock::GetSystemClock());
	if (duration > -1.f)
	{
		arrow.m_timer->Start();
	}

	g_wireFrameVector.push_back(arrow);
}

void DebugAddBasis(Mat44 const& transform, float duration, float length, float radius, [[maybe_unused]] float colorScale, [[maybe_unused]] float alphaScale, DebugRenderMode mode)
{
	Vec3 translation = transform.GetTranslation3D();
	DebugAddWorldArrow(translation, translation + (transform.GetIBasis3D() * length), radius, duration, Rgba8::Red(255), Rgba8::Red(255), mode);
	DebugAddWorldArrow(translation, translation + (transform.GetJBasis3D() * length), radius, duration, Rgba8::Green(255), Rgba8::Green(255), mode);
	DebugAddWorldArrow(translation, translation + (transform.GetKBasis3D() * length), radius, duration, Rgba8::Blue(255), Rgba8::Blue(255), mode);
}

void DebugAddWorldBasis(Mat44 const& transform, float duration, DebugRenderMode mode)
{
	Vec3 translation = transform.GetTranslation3D();
	DebugAddWorldArrow(translation, translation + transform.GetIBasis3D(), .1f, duration, Rgba8::Red(255), Rgba8::Red(255), mode);
	DebugAddWorldArrow(translation, translation + transform.GetJBasis3D(), .1f, duration, Rgba8::Green(255), Rgba8::Green(255), mode);
	DebugAddWorldArrow(translation, translation + transform.GetKBasis3D(), .1f, duration, Rgba8::Blue(255), Rgba8::Blue(255), mode);
}

void DebugAddWorldText(std::string const& text, Mat44 const& transform, float textHeight, Vec2 const& alignment, float duration, Rgba8 const& startColor, Rgba8 const& endColor, DebugRenderMode mode)
{
	DebugText debugText;
	g_font->AddVertsForText3DAtOriginXForward(debugText.m_vertexes, textHeight, text, startColor, 1.f, alignment);
	TransformVertexArray3D(debugText.m_vertexes, transform);
	debugText.m_lifeTime = duration;
	debugText.m_isVisible = true;
	debugText.m_isWorldText = true;
	debugText.m_color = startColor;
	debugText.m_endColor = endColor;
	debugText.m_isBillboard = false;
	debugText.m_timer = new Timer(duration, &Clock::GetSystemClock());
	debugText.m_renderMode = mode;
	if (duration > -1.f)
	{
		debugText.m_timer->Start();
	}
	
	g_textVector.push_back(debugText);

}

void DebugAddWorldBillboardText(std::string const& text, Vec3 const& origin, float textHeight, Vec2 const& alignment, float duration, Rgba8 const& startColor, Rgba8 const& endColor, DebugRenderMode mode)
{
	DebugText debugText;
	g_font->AddVertsForText3DAtOriginXForward(debugText.m_vertexes, textHeight, text, startColor, 1.f, alignment);
	debugText.origin = origin;
	debugText.m_lifeTime = duration;
	debugText.m_isVisible = true;
	debugText.m_isWorldText = true;
	debugText.m_color = startColor;
	debugText.m_endColor = endColor;
	debugText.m_isBillboard = true;
	debugText.m_timer = new Timer(duration, &Clock::GetSystemClock());
	debugText.m_renderMode = mode;
	if (duration > -1.f)
	{
		debugText.m_timer->Start();
	}

	g_textVector.push_back(debugText);
}

void DebugAddScreenText(std::string const& text, AABB2 const& box, float cellHeight, Vec2 const& alignment, float duration, Rgba8 const& startColor, Rgba8 const& endColor)
{
	DebugText debugText;
	g_font->AddVertsForTextInBox2D(debugText.m_vertexes, text, box, cellHeight, startColor, 1.f, alignment, TextBoxMode::SHRINK_TO_FIT);
	debugText.m_lifeTime = duration;
	debugText.m_isVisible = true;
	debugText.m_isWorldText = false;
	debugText.m_color = startColor;
	debugText.m_endColor = endColor;
	debugText.m_isBillboard = false;
	debugText.m_timer = new Timer(duration, &Clock::GetSystemClock());
	if (duration > -1.f)
	{
		debugText.m_timer->Start();
	}

	g_textVector.push_back(debugText);
}

void DebugAddMessage(std::string const& text, float duration, Rgba8 const& color, Rgba8 const& endColor)
{
	DebugText debugText;
	Vec2 clientDimensions = Vec2(g_engine->m_window->GetClientDimensions());

	g_font->AddVertsForTextInBox2D(debugText.m_vertexes, text, AABB2(0.f, 0.f, clientDimensions.x * .3f, clientDimensions.y), 10.f, color, 1.f, Vec2(0.f, 0.f), TextBoxMode::SHRINK_TO_FIT);
	debugText.m_lifeTime = duration;
	debugText.m_isVisible = true;
	debugText.m_isWorldText = false;
	debugText.m_color = color;
	debugText.m_endColor = endColor;
	debugText.m_isBillboard = false;
	debugText.m_timer = new Timer(duration, &Clock::GetSystemClock());
	if (duration > -1.f)
	{
		debugText.m_timer->Start();
	}
	

	g_messages.push_back(debugText);
}

bool Command_DebugRenderClear([[maybe_unused]] EventArgs& args)
{
	DebugRenderClear();
	return false;
}

bool Command_DebugRenderToggle([[maybe_unused]] EventArgs& args)
{
	if (g_isVisible)
	{
		DebugRenderSetHidden();
	}
	else
	{
		DebugRenderSetVisible();
	}
	return false;
}
