#include "Game/Prop.hpp"
#include "Game/Game.hpp"
#include "Engine/Core/Clock.hpp"
#include "Engine/Math/EulerAngles.hpp"
#include "Engine/Math/Mat44.hpp"

Prop::Prop(Game* theGame)
{
	m_game = theGame;
}

void Prop::Update(float deltaSeconds)
{
	m_position += m_velocity * deltaSeconds;
	m_orientation += m_angularVelocity * deltaSeconds;
}

void Prop::Render() const
{
	Mat44 modelToWorld = GetModelToWorldTransform();
	g_engine->m_renderer->SetModelConsts(modelToWorld, m_color);
	g_engine->m_renderer->SetBlendMode(BlendMode::ALPHA);
	g_engine->m_renderer->SetDepthMode(DepthMode::READ_WRITE_LESS_EQUAL);
	g_engine->m_renderer->BindTexture(m_texture);
	g_engine->m_renderer->DrawVertexArray(static_cast<int>(m_vertexes.size()), m_vertexes.data());
}

Mat44 Prop::GetModelToWorldTransform() const
{
		Mat44 translation = Mat44::MakeTranslation3D(m_position);
		Mat44 orientation = m_orientation.GetAsMatrix_IFwd_JLeft_KUp();
		translation.Append(orientation);

		return translation;
}
