#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Core/Rgba8.hpp"
#include "Engine/Renderer/Camera.hpp"
#include "Engine/Core/Vertex.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Renderer/Texture.hpp"
#include "Engine/Math/IntVec2.hpp"
#include "Engine/Renderer/BitmapFont.hpp"
#include "Engine/Renderer/Shader.hpp"
#include "Engine/Renderer/VertexBuffer.hpp"
#include "Engine/Core/FileUtils.hpp"
#include "Engine/Renderer/DefaultShader.hpp"
#include "Engine/Renderer/ConstantBuffer.hpp"
#include "Engine/Core/Image.hpp"
#include "Engine/Renderer/IndexBuffer.hpp"
#include "Engine/Core/VertexPCUTBN.hpp"
#include "Engine/Core/Rgba8.hpp"

#define UNUSED(x) (void)(x);
#include "Third Party/stb/stb_image.h"
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <string>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <dxgi.h>

#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "dxgi.lib")
#pragma comment(lib, "d3dcompiler.lib")

#if defined(ENGINE_DEBUG_RENDER)
#include <dxgidebug.h>
#pragma comment(lib, "dxguid.lib")
#endif

#if defined(ENGINE_DEBUG_RENDER)
void* m_dxgiDebug = nullptr;
void* m_dxgiDebugModule = nullptr;
#endif

#if defined(OPAQUE)
#undef OPAQUE
#endif

struct LightConstants
{
	Vec3 SunDirection;
	float SunIntensity;
	float AmbientIntensity;
	float lightPadding1;
	float lightPadding2;
	float lightPadding3;
};
static const int k_lightConstantsSlot = 9;

struct CameraConstants
{
	Mat44 WorldToCameraTransform;
	Mat44 CameraToRenderTransform;
	Mat44 RenderToClipTransform;
};
static const int k_cameraConstantsSlot = 2;

struct ModelConstants
{
	Mat44 modelToWorldTransform;
	float modelColor[4];
};
static const int k_modelConstantsSlot = 3;

struct PerFrameConstants
{
	int debugInt;
	float time;
	float padding1;
	float padding2;
};
static const int k_perFrameConstantsSlot = 1;


Renderer::Renderer(RenderConfig const& config) {
	m_config = config;

	
}

Renderer::~Renderer() {
	
	for (int textureIndex = 0; textureIndex < (int) m_loadedTextures.size(); ++textureIndex)
	{
		if (m_loadedTextures[textureIndex] != nullptr)
		{
			delete m_loadedTextures[textureIndex];
			m_loadedTextures[textureIndex] = nullptr;
		}
	}

	for (int fontIndex = 0; fontIndex < (int) m_loadedFonts.size(); ++fontIndex)
	{
		if (m_loadedFonts[fontIndex] != nullptr)
		{
			delete m_loadedFonts[fontIndex];
			m_loadedFonts[fontIndex] = nullptr;
		}
	}
}

void Renderer::Startup() 
{
	
	unsigned int deviceFlags = 0;
#if defined(ENGINE_DEBUG_RENDER)
	deviceFlags |= D3D11_CREATE_DEVICE_DEBUG;
#endif

#if defined(ENGINE_DEBUG_RENDER)
	m_dxgiDebugModule = (void*)::LoadLibraryA("dxgidebug.dll");
	if (m_dxgiDebugModule == nullptr)
	{
		ERROR_AND_DIE("Could not load dxgidebug.dll");
	}

	typedef HRESULT(WINAPI* GetDebugModuleCB)(REFIID, void**);
	((GetDebugModuleCB)::GetProcAddress((HMODULE)m_dxgiDebugModule, "DXGIGetDebugInterface"))
		(__uuidof(IDXGIDebug), &m_dxgiDebug);

	if (m_dxgiDebug == nullptr)
	{
		ERROR_AND_DIE("Could not load debug module");
	}
#endif


	DXGI_SWAP_CHAIN_DESC swapChainDesc = { };
	swapChainDesc.BufferDesc.Width = g_engine->m_window->GetClientDimensions().x;
	swapChainDesc.BufferDesc.Height = g_engine->m_window->GetClientDimensions().y;
	swapChainDesc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	swapChainDesc.SampleDesc.Count = 1;
	swapChainDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
	swapChainDesc.BufferCount = 2;
	swapChainDesc.OutputWindow = (HWND)g_engine->m_window->GetHWND();
	swapChainDesc.Windowed = true;
	swapChainDesc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;


	HRESULT hr;
	hr = D3D11CreateDeviceAndSwapChain(nullptr, D3D_DRIVER_TYPE_HARDWARE, NULL, deviceFlags, nullptr, 0, D3D11_SDK_VERSION, &swapChainDesc, &m_swapChain, &m_device, nullptr, &m_deviceContext);
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("Could not create D3D11 device and swap chain");
	}

	//Save back buffer
	ID3D11Texture2D* backBuffer;
	hr = m_swapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), (void**)&backBuffer);
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("Could not get swap chain buffer");
	}

	hr = m_device->CreateRenderTargetView(backBuffer, NULL, &m_renderTargetView);
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("Could not create render target view for swap chain buffer");
	}

	DX_SAFE_RELEASE(backBuffer);


	m_currentShader = CreateShader("Default", g_defaultShaderSource);
	m_defaultShader = m_currentShader;
	
	BindShader(m_currentShader);

	Image defaultImage = Image(IntVec2(2, 2), Rgba8::White(255));
	m_defaultTexture = CreateTextureFromImage(defaultImage, "Default");
	BindTexture(m_defaultTexture);

	m_immediateVBO = CreateVertexBuffer(sizeof(Vertex), sizeof(Vertex));
	m_immediateIBO = CreateIndexBuffer(sizeof(unsigned int));
	m_immediateIVBO = CreateVertexBuffer(sizeof(Vertex_PCUTBN), sizeof(Vertex_PCUTBN));

	m_cameraCBO = CreateConstantBuffer(sizeof(CameraConstants));
	m_modelCBO = CreateConstantBuffer(sizeof(ModelConstants));
	m_lightCBO = CreateConstantBuffer(sizeof(LightConstants));
	m_perFrameCBO = CreateConstantBuffer(sizeof(PerFrameConstants));

	D3D11_RASTERIZER_DESC rasterizerDesc = { };
	rasterizerDesc.FillMode = D3D11_FILL_SOLID;
	rasterizerDesc.CullMode = D3D11_CULL_NONE;
	rasterizerDesc.FrontCounterClockwise = true;
	rasterizerDesc.DepthBias = 0;
	rasterizerDesc.DepthBiasClamp = 0.0f;
	rasterizerDesc.SlopeScaledDepthBias = 0.0f;
	rasterizerDesc.DepthClipEnable = true;
	rasterizerDesc.ScissorEnable = false;
	rasterizerDesc.MultisampleEnable = false;
	rasterizerDesc.AntialiasedLineEnable = true;

	hr = m_device->CreateRasterizerState(&rasterizerDesc, &m_rasterizerStates[(int)RasterizerMode::SOLID_CULL_NONE]);
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("Could not create rasterizer state SOLID_CULL_NONE");
	}

	rasterizerDesc = { };
	rasterizerDesc.FillMode = D3D11_FILL_SOLID;
	rasterizerDesc.CullMode = D3D11_CULL_BACK;
	rasterizerDesc.FrontCounterClockwise = true;
	rasterizerDesc.DepthBias = 0;
	rasterizerDesc.DepthBiasClamp = 0.0f;
	rasterizerDesc.SlopeScaledDepthBias = 0.0f;
	rasterizerDesc.DepthClipEnable = true;
	rasterizerDesc.ScissorEnable = false;
	rasterizerDesc.MultisampleEnable = false;
	rasterizerDesc.AntialiasedLineEnable = true;

	hr = m_device->CreateRasterizerState(&rasterizerDesc, &m_rasterizerStates[(int)RasterizerMode::SOLID_CULL_BACK]);
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("Could not create rasterizer state SOLID_CULL_BACK");
	}

	rasterizerDesc = { };
	rasterizerDesc.FillMode = D3D11_FILL_WIREFRAME;
	rasterizerDesc.CullMode = D3D11_CULL_NONE;
	rasterizerDesc.FrontCounterClockwise = true;
	rasterizerDesc.DepthBias = 0;
	rasterizerDesc.DepthBiasClamp = 0.0f;
	rasterizerDesc.SlopeScaledDepthBias = 0.0f;
	rasterizerDesc.DepthClipEnable = true;
	rasterizerDesc.ScissorEnable = false;
	rasterizerDesc.MultisampleEnable = false;
	rasterizerDesc.AntialiasedLineEnable = true;

	hr = m_device->CreateRasterizerState(&rasterizerDesc, &m_rasterizerStates[(int)RasterizerMode::WIREFRAME_CULL_NONE]);
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("Could not create rasterizer state");
	}

	rasterizerDesc = { };
	rasterizerDesc.FillMode = D3D11_FILL_WIREFRAME;
	rasterizerDesc.CullMode = D3D11_CULL_BACK;
	rasterizerDesc.FrontCounterClockwise = true;
	rasterizerDesc.DepthBias = 0;
	rasterizerDesc.DepthBiasClamp = 0.0f;
	rasterizerDesc.SlopeScaledDepthBias = 0.0f;
	rasterizerDesc.DepthClipEnable = true;
	rasterizerDesc.ScissorEnable = false;
	rasterizerDesc.MultisampleEnable = false;
	rasterizerDesc.AntialiasedLineEnable = true;

	hr = m_device->CreateRasterizerState(&rasterizerDesc, &m_rasterizerStates[(int)RasterizerMode::WIREFRAME_CULL_BACK]);
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("Could not create rasterizer state");
	}

	m_deviceContext->RSSetState(m_rasterizerState);



	D3D11_BLEND_DESC blendDesc = { };
	blendDesc.RenderTarget[0].BlendEnable = TRUE;
	blendDesc.RenderTarget[0].SrcBlend = D3D11_BLEND_ONE;
	blendDesc.RenderTarget[0].DestBlend = D3D11_BLEND_ZERO;
	blendDesc.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;
	blendDesc.RenderTarget[0].SrcBlendAlpha = blendDesc.RenderTarget[0].SrcBlend;
	blendDesc.RenderTarget[0].DestBlendAlpha = blendDesc.RenderTarget[0].DestBlend;
	blendDesc.RenderTarget[0].BlendOpAlpha = blendDesc.RenderTarget[0].BlendOp;
	blendDesc.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
	hr = m_device->CreateBlendState(&blendDesc, &m_blendStates[(int)(BlendMode::OPAQUE)]);
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("Failed to create BlendMode BlendMode::OPAQUE");
	}
	
	blendDesc = { };
	blendDesc.RenderTarget[0].BlendEnable = TRUE;
	blendDesc.RenderTarget[0].SrcBlend = D3D11_BLEND_ONE;
	blendDesc.RenderTarget[0].DestBlend = D3D11_BLEND_ONE;
	blendDesc.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;
	blendDesc.RenderTarget[0].SrcBlendAlpha = blendDesc.RenderTarget[0].SrcBlend;
	blendDesc.RenderTarget[0].DestBlendAlpha = blendDesc.RenderTarget[0].DestBlend;
	blendDesc.RenderTarget[0].BlendOpAlpha = blendDesc.RenderTarget[0].BlendOp;
	blendDesc.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
	hr = m_device->CreateBlendState(&blendDesc, &m_blendStates[(int)(BlendMode::ADDITIVE)]);
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("Failed to create BlendMode BlendMode::ADDITIVE");
	}

	blendDesc = { };
	blendDesc.RenderTarget[0].BlendEnable = TRUE;
	blendDesc.RenderTarget[0].SrcBlend = D3D11_BLEND_SRC_ALPHA;
	blendDesc.RenderTarget[0].DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
	blendDesc.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;
	blendDesc.RenderTarget[0].SrcBlendAlpha = blendDesc.RenderTarget[0].SrcBlend;
	blendDesc.RenderTarget[0].DestBlendAlpha = blendDesc.RenderTarget[0].DestBlend;
	blendDesc.RenderTarget[0].BlendOpAlpha = blendDesc.RenderTarget[0].BlendOp;
	blendDesc.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
	hr = m_device->CreateBlendState(&blendDesc, &m_blendStates[(int) (BlendMode::ALPHA)]);
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("Failed to create BlendMode BlendMode::ALPHA");
	}
	

	D3D11_SAMPLER_DESC samplerDesc = { };
	samplerDesc.Filter = D3D11_FILTER_MIN_MAG_MIP_POINT;
	samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_CLAMP;
	samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_CLAMP;
	samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
	samplerDesc.ComparisonFunc = D3D11_COMPARISON_NEVER;
	samplerDesc.MaxLOD = D3D11_FLOAT32_MAX;
	hr = m_device->CreateSamplerState(&samplerDesc, &m_samplerStates[(int) SamplerMode::POINT_CLAMP]);
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("Failed to create sampler state SamplerMode::POINT_CLAMP");
	}

	samplerDesc = { };
	samplerDesc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
	samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
	samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
	samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
	samplerDesc.ComparisonFunc = D3D11_COMPARISON_NEVER;
	samplerDesc.MaxLOD = D3D11_FLOAT32_MAX;
	hr = m_device->CreateSamplerState(&samplerDesc, &m_samplerStates[(int)SamplerMode::BILINEAR_CLAMP]);
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("Failed to create sampler state SamplerMode::BILINEAR_CLAMP");
	}

	m_samplerState = m_samplerStates[(int) SamplerMode::POINT_CLAMP];
	m_normalState = m_samplerStates[(int)SamplerMode::POINT_CLAMP];

	m_deviceContext->PSSetSamplers(0, 1, &m_samplerState);
	m_deviceContext->PSSetSamplers(1, 1, &m_normalState);

	D3D11_TEXTURE2D_DESC depthTextureDesc = {};
	depthTextureDesc.Width = g_engine->m_window->GetClientDimensions().x;
	depthTextureDesc.Height = g_engine->m_window->GetClientDimensions().y;
	depthTextureDesc.MipLevels = 1;
	depthTextureDesc.ArraySize = 1;
	depthTextureDesc.Usage = D3D11_USAGE_DEFAULT;
	depthTextureDesc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
	depthTextureDesc.BindFlags = D3D11_BIND_DEPTH_STENCIL;
	depthTextureDesc.SampleDesc.Count = 1;

	hr = m_device->CreateTexture2D(&depthTextureDesc, nullptr, &m_depthStencilTexture);
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("Could not create depth stencil texture");
	}

	hr = m_device->CreateDepthStencilView(m_depthStencilTexture, nullptr, &m_depthStencilDSV);
	if(!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("Could not create depth stencil view");
	}

	D3D11_DEPTH_STENCIL_DESC depthStencilDesc = {};
	hr = m_device->CreateDepthStencilState(&depthStencilDesc, &m_depthStencilStates[(int) DepthMode::DISABLE]);
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("CreateDepthStencilState for DepthMode::DISABLE failed");
	}

	depthStencilDesc = {};
	depthStencilDesc.DepthEnable = true;
	depthStencilDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
	depthStencilDesc.DepthFunc = D3D11_COMPARISON_ALWAYS;
	hr = m_device->CreateDepthStencilState(&depthStencilDesc, &m_depthStencilStates[(int)DepthMode::READ_ONLY_ALWAYS]);
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("CreateDepthStencilState for DepthMode::READ_ONLY_ALWAYS failed");
	}

	depthStencilDesc = {};
	depthStencilDesc.DepthEnable = true;
	depthStencilDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
	depthStencilDesc.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;
	hr = m_device->CreateDepthStencilState(&depthStencilDesc, &m_depthStencilStates[(int)DepthMode::READ_ONLY_LESS_EQUAL]);
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("CreateDepthStencilState for DepthMode::READ_ONLY_LESS_EQUAL failed");
	}

	depthStencilDesc = {};
	depthStencilDesc.DepthEnable = true;
	depthStencilDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
	depthStencilDesc.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;
	hr = m_device->CreateDepthStencilState(&depthStencilDesc, &m_depthStencilStates[(int)DepthMode::READ_WRITE_LESS_EQUAL]);
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("CreateDepthStencilState for DepthMode::READ_WRITE_LESS_EQUAL failed");
	}



}

void Renderer::Shutdown()  
{
	for (int rasterizerIndex = 0; rasterizerIndex < (int)RasterizerMode::COUNT; ++rasterizerIndex)
	{
		DX_SAFE_RELEASE(m_rasterizerStates[rasterizerIndex]);
	}
	

	delete m_immediateVBO;
	m_immediateVBO = nullptr;
	delete m_immediateIBO;
	m_immediateIBO = nullptr;
	delete m_immediateIVBO;
	m_immediateIVBO = nullptr;
	delete m_cameraCBO;
	m_cameraCBO = nullptr;
	delete m_modelCBO;
	m_modelCBO = nullptr;
	delete m_lightCBO;
	m_lightCBO = nullptr;
	delete m_perFrameCBO;
	m_perFrameCBO = nullptr;

	DX_SAFE_RELEASE(m_defaultTexture->m_texture);
	DX_SAFE_RELEASE(m_defaultTexture->m_shaderResourceView);

	for (int textureIndex = 0; textureIndex < (int)m_loadedTextures.size(); ++textureIndex)
	{
		if (m_loadedTextures[textureIndex] != nullptr)
		{
			DX_SAFE_RELEASE(m_loadedTextures[textureIndex]->m_texture);
			DX_SAFE_RELEASE(m_loadedTextures[textureIndex]->m_shaderResourceView);
		}
	}

	for (int blendIndex = 0; blendIndex < (int)BlendMode::COUNT; blendIndex++)
	{
		DX_SAFE_RELEASE(m_blendStates[blendIndex]);
	}	
	
	for (int samplerStateIndex = 0; samplerStateIndex < (int)SamplerMode::COUNT; samplerStateIndex++)
	{
		DX_SAFE_RELEASE(m_samplerStates[samplerStateIndex]);
	}

	
	for (int depthModeIndex = 0; depthModeIndex < (int)DepthMode::COUNT; ++depthModeIndex)
	{
		DX_SAFE_RELEASE(m_depthStencilStates[depthModeIndex]);
	}
	DX_SAFE_RELEASE(m_depthStencilDSV);
	DX_SAFE_RELEASE(m_depthStencilTexture);

	if (m_defaultShader != nullptr)
	{
		delete m_defaultShader;
		m_defaultShader = nullptr;
	}

	for (int shaderIndex = 1; shaderIndex < (int)m_loadedShaders.size(); ++shaderIndex)
	{
		if (m_loadedShaders[shaderIndex] != nullptr)
		{
			delete m_loadedShaders[shaderIndex];
			m_loadedShaders[shaderIndex] = nullptr;
		}
	}


	
	if (m_defaultShader != nullptr)
	{
		delete m_defaultShader;
		m_defaultShader = nullptr;
	}
	

	
	DX_SAFE_RELEASE(m_renderTargetView);
	DX_SAFE_RELEASE(m_swapChain);
	DX_SAFE_RELEASE(m_deviceContext);
	DX_SAFE_RELEASE(m_device);

	

#if defined(ENGINE_DEBUG_RENDER)
	((IDXGIDebug*)m_dxgiDebug)->ReportLiveObjects(DXGI_DEBUG_ALL, (DXGI_DEBUG_RLO_FLAGS)(DXGI_DEBUG_RLO_DETAIL | DXGI_DEBUG_RLO_IGNORE_INTERNAL));

	((IDXGIDebug*)m_dxgiDebug)->Release();
	m_dxgiDebug = nullptr;

	::FreeLibrary((HMODULE)m_dxgiDebugModule);
	m_dxgiDebugModule = nullptr;
#endif
}

void Renderer::BeginFrame()  
{

	m_deviceContext->OMSetRenderTargets(1, &m_renderTargetView, m_depthStencilDSV);


}

void Renderer::EndFrame()  
{
	//HDC displayDeviceContext = reinterpret_cast<HDC>(g_engine->m_window->m_displayDeviceContext);
	HRESULT hr;
	hr = m_swapChain->Present(0, 0);
	if (hr == DXGI_ERROR_DEVICE_REMOVED || hr == DXGI_ERROR_DEVICE_RESET)
	{
		ERROR_AND_DIE("Device has been lost, program will now terminate");
	}
}

void Renderer::EndCamera( Camera const& camera) const 
{
	UNUSED(camera);
}

void Renderer::ClearScreen(Rgba8 clearColor) 
{
	
	//glClearColor(.39f, .19f, 0, 1);
// 	float red = static_cast<float>(clearColor.r);
// 	float green = static_cast<float>(clearColor.g);
// 	float blue = static_cast<float>(clearColor.b);
// 	float opacity = static_cast<float>(clearColor.a);
// 	float divisor = 1.f/255.f;
// 	red *= divisor;
// 	green *= divisor;
// 	blue *= divisor;
// 	opacity *= divisor;

	

	//clear screen
	float colorAsFloats[4];
	clearColor.GetAsFloats(colorAsFloats);
	m_deviceContext->ClearRenderTargetView(m_renderTargetView, colorAsFloats);
	m_deviceContext->ClearDepthStencilView(m_depthStencilDSV, D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, 1.f, 0);

}

void Renderer::BeginCamera(Camera const& camera) const 
{
	Vec2 cameraOrthoBottomLeft = camera.GetOrthoBottomLeft();
	Vec2 cameraOrthoTopRight = camera.GetOrthoTopRight();

	CameraConstants cameraConsts = CameraConstants();
	cameraConsts.WorldToCameraTransform = camera.GetWorldToCameraTransform();
	cameraConsts.CameraToRenderTransform = camera.GetCameraToRenderTransform();
	cameraConsts.RenderToClipTransform = camera.GetRenderToClipTransform();
	CopyCPUToGPU(&cameraConsts, (unsigned int)sizeof(CameraConstants), m_cameraCBO);
	BindConstantBuffer(k_cameraConstantsSlot, m_cameraCBO);

	SetModelConsts();

 	D3D11_VIEWPORT viewport = { };
	viewport.TopLeftX = camera.GetCameraViewport().m_mins.x;
	viewport.TopLeftY = camera.GetCameraViewport().m_mins.y;
	viewport.Width = camera.GetCameraViewport().m_maxs.x - camera.GetCameraViewport().m_mins.x;
	viewport.Height = camera.GetCameraViewport().m_maxs.y - camera.GetCameraViewport().m_mins.y;
	viewport.MinDepth = 0.0f;
	viewport.MaxDepth = 1.0f;

	m_deviceContext->RSSetViewports(1, &viewport);


}

void Renderer::DrawVertexArray(int numVertexes, Vertex const* vertexArray) 
{
	CopyCPUToGPU(vertexArray, numVertexes * sizeof(*vertexArray), m_immediateVBO);
	DrawVertexBuffer(m_immediateVBO, numVertexes);
}

void Renderer::DrawVertexArray(int numVertexes, Vertex const* vertexArray, VertexBuffer* vbo)
{
	CopyCPUToGPU(vertexArray, numVertexes * sizeof(*vertexArray), vbo);
	DrawVertexBuffer(vbo, numVertexes);
}

void Renderer::DrawVertexBuffer(VertexBuffer* vbo, unsigned int vertexCount)
{
	BindVertexBuffer(vbo);
	SetStatesIfChanged();
	m_deviceContext->Draw(vertexCount, 0);
	m_blendState = m_blendStates[(int) m_desiredBlendMode];
}

void Renderer::SetBlendMode(BlendMode blendMode)
{
	if (blendMode == BlendMode::ALPHA)
	{
		m_desiredBlendMode = BlendMode::ALPHA;
	}
	else if (blendMode == BlendMode::ADDITIVE)
	{
		m_desiredBlendMode = BlendMode::ADDITIVE;
	}
	else if (blendMode == BlendMode::OPAQUE)
	{
		m_desiredBlendMode = BlendMode::OPAQUE;
	}
	else
	{
		ERROR_AND_DIE("Unknown or unsupported blend mode");
	}
	
}

void Renderer::SetSamplerMode(SamplerMode sampleMode, int slot)
{
	if (slot == 0)
	{
		if (sampleMode == SamplerMode::POINT_CLAMP)
		{
			m_desiredSamplerState = SamplerMode::POINT_CLAMP;
		}
		if (sampleMode == SamplerMode::BILINEAR_CLAMP)
		{
			m_desiredSamplerState = SamplerMode::BILINEAR_CLAMP;
		}
	}
	if (slot == 1)
	{
		if (sampleMode == SamplerMode::POINT_CLAMP)
		{
			m_desiredNormalState = SamplerMode::POINT_CLAMP;
		}
		if (sampleMode == SamplerMode::BILINEAR_CLAMP)
		{
			m_desiredNormalState = SamplerMode::BILINEAR_CLAMP;
		}
	}
	
}

void Renderer::SetRasterizerMode(RasterizerMode rasterizerMode)
{
	m_desiredRasterizerMode = rasterizerMode;
}

void Renderer::SetDepthMode(DepthMode depthMode)
{
	m_desiredDepthMode = depthMode;
}

BitmapFont* Renderer::CreateOrGetFontFromFile(char const* fontFilePathWithNoExtension)
{
	BitmapFont* existingBitmap = GetFontForFile(fontFilePathWithNoExtension);
	if (existingBitmap)
	{
		return existingBitmap;
	}

	BitmapFont* newBitmap = CreateFontFromFile(fontFilePathWithNoExtension);
	return newBitmap;
}

Texture* Renderer::CreateOrGetTextureFromFile(char const* imageFilePath)
{
	// See if we already have this texture previously loaded
	Texture* existingTexture = GetTextureForFileName(imageFilePath); // You need to write this
	if (existingTexture)
	{
		return existingTexture;
	}

	// Never seen this texture before!  Let's load it.
	Texture* newTexture = CreateTextureFromFile(imageFilePath);
	return newTexture;
}

Texture* Renderer::GetTextureForFileName(char const* imageFilePath)
{
	Texture* imageTexture = nullptr;
	for (int i = 0; i < (int) m_loadedTextures.size(); ++i)
	{
		if (m_loadedTextures[i]->m_name == imageFilePath)
		{
			imageTexture = m_loadedTextures[i];
		}
	}
	return imageTexture;
}

BitmapFont* Renderer::CreateFontFromFile(char const* fontFilePathWithNoExtension)
{
	std::string filePathWithExtension = fontFilePathWithNoExtension;
	filePathWithExtension.append(".png");

	Texture* fontTexture = CreateOrGetTextureFromFile(filePathWithExtension.c_str());
	BitmapFont* newBitmap = new BitmapFont(fontFilePathWithNoExtension, *fontTexture);
	m_loadedFonts.push_back(newBitmap);
	return newBitmap;
}

BitmapFont* Renderer::GetFontForFile(char const* fontFilePathWithNoExtension)
{
	BitmapFont* bitmap = nullptr;
	for (int i = 0; i < (int) m_loadedFonts.size(); ++i)
	{
		if (m_loadedFonts[i]->m_fontFilePathWithNoExtension == fontFilePathWithNoExtension)
		{
			bitmap = m_loadedFonts[i];
		}
	}
	return bitmap;
}

Texture* Renderer::CreateTextureFromFile(char const* imageFilePath)
{
	Image* image = CreateImageFromFile(imageFilePath);

	Texture* newTexture = CreateTextureFromImage(*image, imageFilePath);

	return newTexture;
}

Image* Renderer::CreateImageFromFile(char const* imageFilePath)
{
	Image* image = new Image(imageFilePath);
	return image;
}

Texture* Renderer::CreateTextureFromImage(const Image& image, char const* name)
{
	Texture* newTexture = new Texture();
	newTexture->m_name = name;
	newTexture->m_dimensions = image.m_dimensions;
	
	D3D11_TEXTURE2D_DESC textureDesc = { };
	textureDesc.Width = image.m_dimensions.x;
	textureDesc.Height = image.m_dimensions.y;
	textureDesc.MipLevels = 1;
	textureDesc.ArraySize = 1;
	textureDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	textureDesc.SampleDesc.Count = 1;
	textureDesc.Usage = D3D11_USAGE_IMMUTABLE;
	textureDesc.BindFlags = D3D11_BIND_SHADER_RESOURCE;

	D3D11_SUBRESOURCE_DATA textureData;
	textureData.pSysMem = image.GetRawData();
	textureData.SysMemPitch = 4 * image.m_dimensions.x;

	HRESULT hr;
	hr = m_device->CreateTexture2D(&textureDesc, &textureData, &newTexture->m_texture);
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("Could not create Texture2D");
	}
	hr = m_device->CreateShaderResourceView(newTexture->m_texture, NULL, &newTexture->m_shaderResourceView);
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("Could not create ShaderResourceView");
	}

	m_loadedTextures.push_back(newTexture);
	return newTexture;
}

Texture* Renderer::CreateTextureFromData(char const* name, IntVec2 dimensions, int bytesPerTexel, unsigned char* texelData)
{
	// Check if the load was successful
	GUARANTEE_OR_DIE(texelData, "CreateTextureFromData failed for \"%s\" - texelData was null!");
	GUARANTEE_OR_DIE(bytesPerTexel >= 3 && bytesPerTexel <= 4, "CreateTextureFromData failed for \"%s\" - unsupported BPP=%i (must be 3 or 4)");
	GUARANTEE_OR_DIE(dimensions.x > 0 && dimensions.y > 0, "CreateTextureFromData failed for \"%s\" - illegal texture dimensions (%i x %i)");

	Texture* newTexture = new Texture();
	newTexture->m_name = name; // NOTE: m_name must be a std::string, otherwise it may point to temporary data!
	newTexture->m_dimensions = dimensions;



	// Pick the appropriate OpenGL format (RGB or RGBA) for this texel data
	//GLenum bufferFormat = GL_RGBA; // the format our source pixel data is in; any of: GL_RGB, GL_RGBA, GL_LUMINANCE, GL_LUMINANCE_ALPHA, ...
	if (bytesPerTexel == 3)
	{
		//bufferFormat = ;
	}
	//GLenum internalFormat = bufferFormat; // the format we want the texture to be on the card; technically allows us to translate into a different texture format as we upload to OpenGL

	m_loadedTextures.push_back(newTexture);
	return newTexture;
}


void Renderer::BindTexture(Texture* texture)
{
	if (texture == nullptr)
	{
		texture = m_loadedTextures[0];
	}

	m_deviceContext->PSSetShaderResources(0, 1, &texture->m_shaderResourceView);
}

void Renderer::BindTexture(Texture* texture, int slot)
{
	if (texture == nullptr)
	{
		texture = m_loadedTextures[0];
	}

	m_deviceContext->PSSetShaderResources(slot, 1, &texture->m_shaderResourceView);
}

Shader* Renderer::CreateShader(char const* shaderName, char const* shaderSource, VertexType type)
{
	ShaderConfig shaderConfig;
	shaderConfig.m_name = shaderName;
	Shader* shader = new Shader(shaderConfig);
	std::vector<uint8_t> vertexByteCode;
	CompileShaderToByteCode(vertexByteCode, shaderName, shaderSource, shaderConfig.m_vertexEntryPoint.c_str(), "vs_5_0");
	
	HRESULT hr;
	hr = m_device->CreateVertexShader(vertexByteCode.data(), vertexByteCode.size(), NULL, &shader->m_vertexShader);
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("Could not create vertex shader");
	}
	std::vector<uint8_t> pixelByteCode;

	CompileShaderToByteCode(pixelByteCode, shaderName, shaderSource, shaderConfig.m_pixelEntryPoint.c_str(), "ps_5_0");
	hr = m_device->CreatePixelShader(pixelByteCode.data(), pixelByteCode.size(), NULL, &shader->m_pixelShader);
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("Could not create pixel shader");
	}
		

	if(type == VertexType::VERTEX_PCU)
	{
		D3D11_INPUT_ELEMENT_DESC inputElementDesc[] = {
				{"POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, offsetof(Vertex, m_pos), D3D11_INPUT_PER_VERTEX_DATA, 0},
				{"COLOR", 0, DXGI_FORMAT_R8G8B8A8_UNORM, 0, offsetof(Vertex, m_color), D3D11_INPUT_PER_VERTEX_DATA, 0},
				{"TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, offsetof(Vertex, m_uvTexCoord), D3D11_INPUT_PER_VERTEX_DATA, 0},
		};

		UINT numElements = ARRAYSIZE(inputElementDesc);
		hr = m_device->CreateInputLayout(inputElementDesc, numElements, vertexByteCode.data(), vertexByteCode.size(), &shader->m_inputLayout);
		if (!SUCCEEDED(hr))
		{
			ERROR_AND_DIE("Could not create vertex layout for Vertex (PCU)");
		}

		m_loadedShaders.push_back(shader);
	}
	if(type == VertexType::VERTEX_PCUTBN)
	{
		D3D11_INPUT_ELEMENT_DESC inputElementDescTBN[] = {
						{"POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0},
						{"COLOR", 0, DXGI_FORMAT_R8G8B8A8_UNORM, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0},
						{"TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0},
						{"TANGENT", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0},
						{"BITANGENT", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0},
						{"NORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		};

		UINT numElementsTBN = ARRAYSIZE(inputElementDescTBN);
		hr = m_device->CreateInputLayout(inputElementDescTBN, numElementsTBN, vertexByteCode.data(), vertexByteCode.size(), &shader->m_inputLayout);
		if (!SUCCEEDED(hr))
		{
			ERROR_AND_DIE("Could not create vertex layout for Vertex (PCUTBN)");
		}
		m_loadedShaders.push_back(shader);
	}

	return shader;
}

Shader* Renderer::CreateShader(char const* shaderName, VertexType type)
{
	std::string stringShaderName = std::string(shaderName);
	stringShaderName.append(".hlsl");
	std::string shaderSource;
	FileReadToString(shaderSource, stringShaderName);
	Shader* shader = CreateShader(stringShaderName.c_str(), shaderSource.c_str(), type);
	return shader;
}

bool Renderer::CompileShaderToByteCode(std::vector<unsigned char>& outByteCode, char const* name, char const* source, char const* entryPoint, char const* target)
{
	DWORD shaderFlags = D3DCOMPILE_OPTIMIZATION_LEVEL3;
#if defined(ENGINE_DEBUG_RENDER)
	shaderFlags = D3DCOMPILE_DEBUG;
	shaderFlags |= D3DCOMPILE_SKIP_OPTIMIZATION;
	shaderFlags |= D3DCOMPILE_WARNINGS_ARE_ERRORS;
#endif
	ID3DBlob* shaderBlob = NULL;
	ID3DBlob* errorBlob = NULL;
	HRESULT hr;
	hr = D3DCompile(source, strlen(source),
		name, nullptr, nullptr, entryPoint, target, shaderFlags, 0, &shaderBlob, &errorBlob);
	if (SUCCEEDED(hr))
	{
		outByteCode.resize(shaderBlob->GetBufferSize());
		memcpy(outByteCode.data(), shaderBlob->GetBufferPointer(), shaderBlob->GetBufferSize());

	}
	else
	{
		if (errorBlob != NULL)
		{
			DebuggerPrintf((char*)errorBlob->GetBufferPointer());
		}
		ERROR_AND_DIE("Could not compile vertex shader");
	}

	shaderBlob->Release();
	if (errorBlob != NULL)
	{
		errorBlob->Release();
	}
	return false;
}

void Renderer::BindShader(Shader* shader)
{
	if (shader == nullptr)
	{
		shader = m_defaultShader;
	}
	m_deviceContext->VSSetShader(shader->m_vertexShader, nullptr, 0);
	m_deviceContext->PSSetShader(shader->m_pixelShader, nullptr, 0);
	m_deviceContext->IASetInputLayout(shader->m_inputLayout);
}

VertexBuffer* Renderer::CreateVertexBuffer(const unsigned int size, unsigned int stride)
{
	VertexBuffer* vertexBuffer = new VertexBuffer(m_device, size, stride);
	return vertexBuffer;
}

void Renderer::CopyCPUToGPU(const void* data, unsigned int size, VertexBuffer* vbo) const
{
	if (vbo->GetSize() < size)
	{
		vbo->Resize(size);
	}
	D3D11_MAPPED_SUBRESOURCE resource;
	HRESULT hr = m_deviceContext->Map(vbo->m_buffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &resource);
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("Failed to map vertex buffer");
	}
	memcpy(resource.pData, data, size);
	m_deviceContext->Unmap(vbo->m_buffer, 0);
}

void Renderer::BindVertexBuffer(VertexBuffer* vbo) const
{
	UINT startOffset = 0;
	m_deviceContext->IASetVertexBuffers(0, 1, &vbo->m_buffer, &vbo->m_stride, &startOffset);

	m_deviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
}

VertexBuffer* Renderer::GetDefaultVBO() const
{
	return m_immediateVBO;
}

VertexBuffer* Renderer::GetDefaultIVBO() const
{
	return m_immediateIVBO;
}

IndexBuffer* Renderer::CreateIndexBuffer(const unsigned int size)
{
	IndexBuffer* indexBuffer = new IndexBuffer(m_device, size);
	return indexBuffer;
}

void Renderer::CopyCPUToGPU(const void* data, unsigned int size, IndexBuffer* ibo) const
{
	if (ibo->m_size < size)
	{
		ibo->Resize(size * sizeof(unsigned int));
	}
	D3D11_MAPPED_SUBRESOURCE resource;
	HRESULT hr = m_deviceContext->Map(ibo->m_buffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &resource);
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("Failed to map index buffer");
	}
	memcpy(resource.pData, data, size);
	m_deviceContext->Unmap(ibo->m_buffer, 0);
}

void Renderer::DrawIndexedVertexBuffer(VertexBuffer* vbo, IndexBuffer* ibo, unsigned int indexCount)
{
	BindVertexBuffer(vbo);
	
	BindIndexBuffer(ibo);
	SetStatesIfChanged();
	m_deviceContext->DrawIndexed((UINT)indexCount, 0, 0);
	m_blendState = m_blendStates[(int)m_desiredBlendMode];


}

void Renderer::DrawIndexedVertexArray(int numVertexes, Vertex_PCUTBN const* vertexes, unsigned int* indexes, int indexCount)
{
	CopyCPUToGPU(vertexes, numVertexes * sizeof(Vertex_PCUTBN), m_immediateIVBO);

	if ((int) m_immediateIBO->m_size < indexCount)
	{
		m_immediateIBO->Resize(indexCount * sizeof(unsigned int));
	}
	D3D11_MAPPED_SUBRESOURCE resource;
	HRESULT hr = m_deviceContext->Map(m_immediateIBO->m_buffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &resource);
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("Failed to map index buffer");
	}
	memcpy(resource.pData, indexes, indexCount * sizeof(unsigned int));
	m_deviceContext->Unmap(m_immediateIBO->m_buffer, 0);

	DrawIndexedVertexBuffer(m_immediateIVBO, m_immediateIBO, indexCount);

}

void Renderer::DrawIndexedVertexArray(int numVertexes, Vertex_PCUTBN const* vertexes, unsigned int* indexes, int indexCount, VertexBuffer* ivbo, IndexBuffer* ibo)
{
	CopyCPUToGPU(vertexes, numVertexes * sizeof(Vertex_PCUTBN), ivbo);
	if ((int)ibo->m_size < indexCount)
	{
		ibo->Resize(indexCount * sizeof(unsigned int));
	}
	D3D11_MAPPED_SUBRESOURCE resource;
	HRESULT hr = m_deviceContext->Map(ibo->m_buffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &resource);
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("Failed to map index buffer");
	}
	memcpy(resource.pData, indexes, indexCount * sizeof(unsigned int));
	m_deviceContext->Unmap(ibo->m_buffer, 0);

	DrawIndexedVertexBuffer(ivbo, ibo, indexCount);
}

void Renderer::BindIndexBuffer(IndexBuffer* ibo)
{
	m_deviceContext->IASetIndexBuffer(ibo->m_buffer, DXGI_FORMAT_R32_UINT, 0);
}

ConstantBuffer* Renderer::CreateConstantBuffer(const unsigned int size)
{
	ConstantBuffer* cbo = new ConstantBuffer((size_t)size);
	UINT constantBufferSize = (UINT)size;
	D3D11_BUFFER_DESC bufferDesc = { };
	bufferDesc.Usage = D3D11_USAGE_DYNAMIC;
	bufferDesc.ByteWidth = constantBufferSize;
	bufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
	bufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
	HRESULT hr;
	hr = m_device->CreateBuffer(&bufferDesc, nullptr, &cbo->m_buffer);
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("Could not create constant buffer");
	}
	return cbo;
}

void Renderer::CopyCPUToGPU(void* data, unsigned int size, ConstantBuffer* cbo) const
{
	D3D11_MAPPED_SUBRESOURCE resource;
	HRESULT hr = m_deviceContext->Map(cbo->m_buffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &resource);
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("Failed to map vertex buffer");
	}
	memcpy(resource.pData, data, size);
	m_deviceContext->Unmap(cbo->m_buffer, 0);
}

void Renderer::BindConstantBuffer(int slot, ConstantBuffer* cbo) const
{
	m_deviceContext->VSSetConstantBuffers((UINT)slot, 1, &cbo->m_buffer);
	m_deviceContext->PSSetConstantBuffers((UINT)slot, 1, &cbo->m_buffer);
}

void Renderer::SetModelConsts(Mat44 modelToWorld, Rgba8 modelColor) const
{
	ModelConstants* modelConsts = new ModelConstants();
	modelConsts->modelToWorldTransform = modelToWorld;
	modelColor.GetAsFloats(modelConsts->modelColor);
	CopyCPUToGPU(modelConsts, (unsigned int)sizeof(ModelConstants), m_modelCBO);
	BindConstantBuffer(k_modelConstantsSlot, m_modelCBO);
	delete modelConsts;
}

void Renderer::SetLightConsts(Vec3 const& sunPosition, float sunIntensity, float ambientIntensity)
{
	LightConstants* lightConsts = new LightConstants();
	lightConsts->AmbientIntensity = ambientIntensity;
	lightConsts->SunIntensity = sunIntensity;
	lightConsts->SunDirection = sunPosition;
	CopyCPUToGPU(lightConsts, (unsigned int)sizeof(LightConstants), m_lightCBO);
	BindConstantBuffer(k_lightConstantsSlot, m_lightCBO);
	delete lightConsts;
}

void Renderer::SetPerFrameConsts(int debugInt, float time)
{	
	PerFrameConstants perFrameConsts = PerFrameConstants();
	perFrameConsts.debugInt = debugInt;
	perFrameConsts.time = time;
	CopyCPUToGPU(&perFrameConsts, (unsigned int)sizeof(PerFrameConstants), m_perFrameCBO);
	BindConstantBuffer(k_perFrameConstantsSlot, m_perFrameCBO);
}

void Renderer::SetStatesIfChanged()
{
	if (m_blendStates[(int) m_desiredBlendMode] != m_blendState)
	{
		m_blendState = m_blendStates[(int)m_desiredBlendMode];
     	float blendFactor[4] = { 0.f, 0.f, 0.f, 0.f };
		UINT sampleMask =  0xffffffff;
		m_deviceContext->OMSetBlendState(m_blendState, blendFactor, sampleMask);
		
	}

	if (m_samplerStates[(int)m_desiredSamplerState] != m_samplerState)
	{
		m_deviceContext->PSSetSamplers(0, 1, &m_samplerStates[(int)m_desiredSamplerState]);
	}
	if (m_samplerStates[(int)m_desiredNormalState] != m_normalState)
	{
		m_deviceContext->PSSetSamplers(0, 1, &m_samplerStates[(int)m_desiredNormalState]);
	}

	if (m_rasterizerStates[(int)m_desiredRasterizerMode] != m_rasterizerState)
	{
		m_rasterizerState = m_rasterizerStates[(int)m_desiredRasterizerMode];
		m_deviceContext->RSSetState(m_rasterizerState);
	}

	if (m_depthStencilStates[(int)m_desiredDepthMode] != m_depthStencilState)
	{
		m_depthStencilState = m_depthStencilStates[(int)m_desiredDepthMode];
		m_deviceContext->OMSetDepthStencilState(m_depthStencilState, 0);
	}
}
