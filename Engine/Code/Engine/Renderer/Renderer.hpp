#pragma once
#include "Game/EngineBuildPreferences.hpp"
#include "Engine/Math/Mat44.hpp"
#include "Engine/Renderer/Shader.hpp"
#include "Engine/Core/Rgba8.hpp"
#include <vector>

#define DX_SAFE_RELEASE( dxObject ) \
{								    \
	if ( ( dxObject ) != nullptr )  \
	{							    \
		( dxObject )->Release();	\
		( dxObject ) = nullptr;	    \
	}							    \
}								   

#if defined(OPAQUE)
#undef OPAQUE
#endif

struct Rgba8;
struct Vertex;
struct Vertex_PCUTBN;
struct IntVec2;
struct ID3D11RasterizerState;
struct ID3D11Device;
struct ID3D11DeviceContext;
struct ID3D11Texture2D;
struct ID3D11DepthStencilView;
struct ID3D11RenderTargetView;
struct IDXGISwapChain;
struct ID3D11BlendState;
struct ID3D11SamplerState;
struct ID3D11DepthStencilState;
struct Mat44;
class Camera;
class Window;
class Texture;
class BitmapFont;
class Shader;
class VertexBuffer;
class IndexBuffer;
class Image;
class ConstantBuffer;


enum class BlendMode
{
	ALPHA,
	ADDITIVE,
	OPAQUE,
	COUNT,
};

enum class SamplerMode
{
	POINT_CLAMP,
	BILINEAR_CLAMP,
	COUNT,
};

enum class RasterizerMode
{
	SOLID_CULL_NONE,
	SOLID_CULL_BACK,
	WIREFRAME_CULL_NONE,
	WIREFRAME_CULL_BACK,
	COUNT
};

enum class DepthMode
{
	DISABLE,
	READ_ONLY_ALWAYS,
	READ_ONLY_LESS_EQUAL,
	READ_WRITE_LESS_EQUAL,
	COUNT
};

enum class ShaderMode
{
	DEFAULT,
	DIFFUSE,
	COUNT
};

struct RenderConfig 
{
	bool			m_isEnabled	= true;
};


class Renderer 
{
public:
	Renderer(RenderConfig const& config);
	~Renderer();
	void Startup();
	void Shutdown();
	void BeginFrame();
	void EndFrame();

	void ClearScreen(Rgba8 clearColor);
	void BeginCamera(Camera const& camera) const;
	void EndCamera(Camera const& camera) const;
	void DrawVertexArray(int numVertexes, Vertex const* vertexArray);
	void DrawVertexArray(int numVertexes, Vertex const* vertexArray, VertexBuffer* vbo);
	void DrawVertexBuffer(VertexBuffer* vbo, unsigned int vertexCount);

	void SetBlendMode(BlendMode blendMode);
	void SetSamplerMode(SamplerMode sampleMode, int slot=0);
	void SetRasterizerMode(RasterizerMode rasterizerMode);
	void SetDepthMode(DepthMode depthMode);

	BitmapFont* CreateOrGetFontFromFile(char const* fontFilePathWithNoExtension);
	Texture* CreateOrGetTextureFromFile(char const* imageFilePath);
	void BindTexture(Texture* texture);
	void BindTexture(Texture* texture, int slot);

	Shader* CreateShader(char const* shaderName, char const* shaderSource, VertexType type = VertexType::VERTEX_PCU);
	Shader* CreateShader(char const* shaderName, VertexType type = VertexType::VERTEX_PCU);
	bool CompileShaderToByteCode(std::vector<unsigned char>& outByteCode, char const* name, char const* source, char const* entryPoint, char const* target);
	void BindShader(Shader*  shader);

	VertexBuffer* CreateVertexBuffer(const unsigned int size, unsigned int stride);
	void CopyCPUToGPU(const void* data, unsigned int size, VertexBuffer* vbo) const;
	void BindVertexBuffer(VertexBuffer* vbo) const;
	VertexBuffer* GetDefaultVBO() const;
	VertexBuffer* GetDefaultIVBO() const;

	IndexBuffer* CreateIndexBuffer(const unsigned int size);
	void CopyCPUToGPU(const void* data, unsigned int size, IndexBuffer* ibo) const;
	void DrawIndexedVertexBuffer(VertexBuffer* vbo, IndexBuffer* ibo, unsigned int indexCount);
	void DrawIndexedVertexArray(int numVertexes, Vertex_PCUTBN const* vertexes, unsigned int* indexes, int indexCount);
	void DrawIndexedVertexArray(int numVertexes, Vertex_PCUTBN const* vertexes, unsigned int* indexes, int indexCount, VertexBuffer* ivbo, IndexBuffer* ibo);
	void BindIndexBuffer(IndexBuffer* ibo);

	ConstantBuffer* CreateConstantBuffer(const unsigned int size);
	void CopyCPUToGPU(void* data, unsigned int size, ConstantBuffer* cbo) const;
	void BindConstantBuffer(int slot, ConstantBuffer* cbo) const;

	void SetModelConsts(Mat44 modelToWorld = Mat44(), Rgba8 modelColor = Rgba8::White(255)) const;
	void SetLightConsts(Vec3 const& sunPosition, float sunIntensity, float ambientIntensity);
	void SetPerFrameConsts(int debugInt, float time);

	void SetStatesIfChanged() ;
	
private:
	Image* CreateImageFromFile(char const* imageFilePath);
	Texture* CreateTextureFromImage(const Image& image, char const* name);
	Texture* CreateTextureFromData(char const* name, IntVec2 dimensions, int bytesPerTexel, unsigned char* texelData);
	Texture* CreateTextureFromFile(char const* imageFilePath);
	Texture* GetTextureForFileName(char const* imageFilePath);
	BitmapFont* CreateFontFromFile(char const* fontFilePathWithNoExtension);
	BitmapFont* GetFontForFile(char const* fontFilePathWithNoExtension);
	
public:
	RenderConfig m_config;
	std::vector<Texture*> m_loadedTextures;
	std::vector<BitmapFont*> m_loadedFonts;
	Texture* m_defaultTexture = nullptr;

protected:
	ID3D11BlendState* m_blendState = nullptr;
	BlendMode m_desiredBlendMode = BlendMode::ALPHA;
	ID3D11BlendState* m_blendStates[(int) (BlendMode::COUNT)] = {};

	ID3D11SamplerState* m_samplerState = nullptr;
	ID3D11SamplerState* m_normalState = nullptr;
	SamplerMode m_desiredSamplerState = SamplerMode::POINT_CLAMP;
	SamplerMode m_desiredNormalState = SamplerMode::POINT_CLAMP;
	ID3D11SamplerState* m_samplerStates[(int) (SamplerMode::COUNT)] = {};

	ID3D11Texture2D* m_depthStencilTexture = nullptr;
	ID3D11DepthStencilView* m_depthStencilDSV = nullptr;
	ID3D11DepthStencilState* m_depthStencilState = nullptr;
	DepthMode m_desiredDepthMode = DepthMode::READ_WRITE_LESS_EQUAL;
	ID3D11DepthStencilState* m_depthStencilStates[(int) DepthMode::COUNT] = {};

	ID3D11RasterizerState* m_rasterizerState = nullptr;
	RasterizerMode m_desiredRasterizerMode = RasterizerMode::SOLID_CULL_NONE;
	ID3D11RasterizerState* m_rasterizerStates[(int) RasterizerMode::COUNT];

	ID3D11RenderTargetView* m_renderTargetView = nullptr;
	ID3D11Device* m_device = nullptr;
	ID3D11DeviceContext* m_deviceContext = nullptr;
	IDXGISwapChain* m_swapChain = nullptr;

	std::vector<Shader*> m_loadedShaders;
	Shader* m_currentShader = nullptr;
	Shader* m_defaultShader = nullptr;

	VertexBuffer* m_immediateVBO = nullptr;
	VertexBuffer* m_immediateIVBO = nullptr;
	IndexBuffer* m_immediateIBO = nullptr;
	ConstantBuffer* m_cameraCBO = nullptr;
	ConstantBuffer* m_modelCBO = nullptr;
	ConstantBuffer* m_lightCBO = nullptr;
	ConstantBuffer* m_perFrameCBO = nullptr;

};