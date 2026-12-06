#include"../Include/SSB/Renderer/Renderer.h"

namespace SSB::Renderer
{
	void Renderer::SetViewport(int x, int y, int width, int height) const
	{
		glViewport(x, y, width, height);
	}

	void Renderer::clear(float red, float green, float blue, float alpha ) const
	{
		glClearColor(red, green, blue, alpha);

		glClear(GL_COLOR_BUFFER_BIT);
	}

	void Renderer::DrawTriagles(const VertexArray& vertexArray, const Shader& shader, GLsizei vertexCount) const
	{
		shader.Bind();
		vertexArray.Bind();

		glDrawArrays(GL_TRIANGLES, 0, vertexCount);

		vertexArray.Unbind();
		shader.Unbind();
	}
}