#include "Engine/Renderer/IndexBuffer.hpp"
#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Core/Vertex.hpp"
#include "Engine/Core/VertexPCUTBN.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include <d3d11.h>


IndexBuffer::IndexBuffer(ID3D11Device* device, unsigned int size)
{
	m_device = device;
	m_size = size;

	Create();
}

IndexBuffer::~IndexBuffer()
{
	DX_SAFE_RELEASE(m_buffer);
}

void IndexBuffer::Create()
{
	UINT indexBufferSize = (UINT)m_size;
	D3D11_BUFFER_DESC bufferDesc = { };
	bufferDesc.Usage = D3D11_USAGE_DYNAMIC;
	bufferDesc.ByteWidth = indexBufferSize;
	bufferDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
	bufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
	HRESULT hr;
	hr = m_device->CreateBuffer(&bufferDesc, nullptr, &m_buffer);
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("Could not create index buffer");
	}
}

void IndexBuffer::Resize(unsigned int size)
{
	m_size = size / sizeof(unsigned int);
	m_buffer->Release();
	UINT indexBufferSize = (UINT)size;
	D3D11_BUFFER_DESC bufferDesc = { };
	bufferDesc.Usage = D3D11_USAGE_DYNAMIC;
	bufferDesc.ByteWidth = indexBufferSize;
	bufferDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
	bufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
	HRESULT hr;
	hr = m_device->CreateBuffer(&bufferDesc, nullptr, &m_buffer);
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("Could not create index buffer");
	}
}

unsigned int IndexBuffer::GetSize() const
{
	return m_size;
}

unsigned int IndexBuffer::GetStride() const
{
	return sizeof(unsigned int);
}

unsigned int IndexBuffer::GetCount() const
{
	return m_size / GetStride();
}