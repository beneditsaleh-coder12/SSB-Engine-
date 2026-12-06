#pragma once

#include"Shader.h"
#include"VertexArray.h"

#include<glad/gl.h>

namespace SSB::Renderer
{
	class SSB_RENDERER_API Renderer
	{
	public:
		Renderer() = default;

		void SetViewport(int x, int y, int width, int height) const;

		void clear(float red, float green, float blue, float alpha = 1.0f) const;

		void DrawTriagles(const VertexArray& vertexArray, const Shader& shader, GLsizei vertexCount) const;
	};
}