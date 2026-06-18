#pragma once
#include "Engine/Core/Vertex.hpp"
#include "Engine/Core/VertexPCUTBN.hpp"
#include "Engine/Math/EulerAngles.hpp"

#include <vector>

class Game;
class Texture;

class Prop
{
public:
	Prop(Game* theGame);
	~Prop() = default;

	void Update(float deltaSeconds);
	void Render() const;

	Mat44 GetModelToWorldTransform() const;

public:
	std::vector<Vertex> m_vertexes;
	std::vector<Vertex_PCUTBN> m_tbnVerts;
	std::vector<unsigned int> indexes;
	Rgba8 m_color = Rgba8::White(255);
	Texture* m_texture = nullptr;
	Game* m_game = nullptr;
	Vec3		m_position;
	Vec3		m_velocity;
	EulerAngles m_orientation;
	EulerAngles m_angularVelocity;
	bool m_isDead = false;
	bool m_isGarbage = false;
};