#pragma once

struct ID3D11Device;
struct ID3D11Buffer;

class IndexBuffer
{
	friend class Renderer;

public:
	IndexBuffer(ID3D11Device* device, unsigned int size);
	IndexBuffer(const IndexBuffer& copy) = delete;
	virtual ~IndexBuffer();

	void Create();
	void Resize(unsigned int size);

	unsigned int GetSize() const;
	unsigned int GetStride() const;
	unsigned int GetCount() const;

private:
	ID3D11Buffer* m_buffer = nullptr;
	ID3D11Device* m_device = nullptr;
	unsigned int m_size = 0;

};