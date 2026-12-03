#pragma once
#include <SDL3/SDL.h>
#include<SDL3_ttf/SDL_ttf.h>
#include <SDL3_image/SDL_image.h>
#include "Math/Transform.h"
#include "Renderer/Model.h"
#include "Uniforms.h"
#include "Light.h"


namespace sr
{
	class Texture;

	class Renderer
	{
	public:
		bool Initialize(const char* name, int width, int height);
		void Quit() const;

		void Clear() const;
		void Present() const;

		bool BeginFrame();
		bool EndFrame();

		void BeginRenderPass();
		void BeginRenderPass(Texture& cTex, Texture& dTex);

		void EndRenderPass();

		void SetColor(Uint8 r, Uint8 g, Uint8 b, Uint8 a = 255) const;
		void SetColor(float r, float g, float b, float a = 1.0f) const;
		void SetColor(const Vector3& v, float a = 1.0f) const;

		void DrawPoint(float x, float y) const;
		void DrawFillRect(float x, float y, float width, float height) const; 
		void DrawRect(float x, float y, float width, float height) const;
		void DrawLine(float x1, float y1, float x2, float y2) const;
		
		
		void DebugText(float x, float y, const char* text) const;

		int GetWidth() const { return m_width; }
		int GetHeight() const { return m_height; }

		SDL_GPUDevice* GetGPUDevice() const { return m_gpuDevice; }
		SDL_Window* GetWindow() const { return m_window; }
		SDL_GPUCommandBuffer* GetGPUCommandBuffer() const { return m_cmdBuf; }
		SDL_GPUTexture* GetGPUSwapchainTexture() const { return m_swapchainTexture; }

		void SetPipeline(const class Pipeline& pipeline) const;
		void SetVertexBuffer(const class VertexBuffer& vertexBuffer) const;
		void SetIndexBuffer(const class IndexBuffer& indexBuffer) const;

		void SetFragmentTexture(uint32_t slot, const class Texture& texture);

		void CreateDepthBuffer();

		void Draw(uint32_t vertexCount);
		void DrawIndex(const class IndexBuffer& indexBuffer) const;

		void SetVertexUniform(UniformSlot slot, const void* data, uint32_t size) const;
		void SetFragmentUniform(UniformSlot slot, const void* data, uint32_t size) const;

		void SetFragmentTexture(uint32_t slot, const class Texture& texture) const;
		void SetMaterial(const class MaterialInstance& matInstance) const;

		void SetClearColor(glm::vec3 clearColor) { m_clearColor = clearColor; }
		glm::vec3 GetClearColor() { return m_clearColor; }

	private:
		friend class Text;
		friend class Texture;
		friend class Shader;
		friend class VertexBuffer;
		friend class IndexBuffer;
		friend class Model;
		friend class Material;

		SDL_Window* m_window = nullptr;
		SDL_Renderer* m_renderer = nullptr;

		SDL_GPUDevice* m_gpuDevice = nullptr;
		SDL_GPUCommandBuffer* m_cmdBuf = nullptr;
		SDL_GPURenderPass* m_renderPass = nullptr;

		SDL_GPUTexture* m_depthTexture = nullptr;
		SDL_GPUTexture* m_swapchainTexture = nullptr;

		int m_width = 0;
		int m_height = 0;

		glm::vec3 m_clearColor{ 0 };
	};
}

