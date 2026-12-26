#include "PixelPCH.h"
#include "Renderer.h"

namespace Pixel
{
	Renderer::Renderer()
	{
	
	}

	Renderer::~Renderer()
	{
	
		
	}

	void Renderer::submit(const RenderCommand& rc)
	{
		m_RenderQueue.emplace_back(rc);
	}

	void Renderer::flush()
	{
		for (const RenderCommand& cmd : m_RenderQueue)
		{
			//Bind to model shader
			//TODO: Sort renderqueue by ShaderID? by VAOID and draw instanced?
			glUseProgram(cmd.shader->ID());

			//Set Textures
			for (i32 i = 0; i < cmd.textureIDs.size(); i++)
			{
				glActiveTexture(GL_TEXTURE0 + i);
				glBindTexture(GL_TEXTURE_2D, cmd.textureIDs.at(i)->ID());
			}

			//Set Uniforms
			for (const Uniform& u : cmd.uniforms)
			{
				std::visit([&](const auto& value) {
					cmd.shader->setUniform(u.name, value);
					}, u.value);
			}

			//Bind to Vertex Array
			glBindVertexArray(cmd.VAO);
			glDrawElements(GL_TRIANGLES, cmd.indicesCount, GL_UNSIGNED_INT, 0);
		}

		m_RenderQueue.clear();
	}
}
