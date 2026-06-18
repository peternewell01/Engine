#pragma once

class Renderer;
struct ID3D11Buffer;

class ConstantBuffer
{
	friend class Renderer;

public:
	ConstantBuffer(size_t size);
	ConstantBuffer(const ConstantBuffer& copy) = delete;
	virtual ~ConstantBuffer();

private:
	size_t m_size;
	ID3D11Buffer* m_buffer = nullptr;
};