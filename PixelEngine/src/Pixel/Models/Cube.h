#pragma once
#include "Pixel/Models/Model.h"

namespace Pixel
{
	class Cube : public Model
	{
	public:
		Cube(
			AssetManager& assets, std::string name, std::string shaderName, std::vector<std::string> textureNames = {})
			: Model(assets,std::move(name),vertices(),indices(),std::move(shaderName),std::move(textureNames))
		{}
		~Cube() {}

	private:
		static const std::vector<f32>& vertices()
		{

            static const std::vector<f32> data = {
                // positions          // normals                 // texture coords
            -0.5f, -0.5f, -0.5f,      0.0f,  0.0f, -1.0f,        0.0f, 0.0f,
             0.5f, -0.5f, -0.5f,      0.0f,  0.0f, -1.0f,        1.0f, 0.0f,
             0.5f,  0.5f, -0.5f,      0.0f,  0.0f, -1.0f,        1.0f, 1.0f,
             0.5f,  0.5f, -0.5f,      0.0f,  0.0f, -1.0f,        1.0f, 1.0f,
            -0.5f,  0.5f, -0.5f,      0.0f,  0.0f, -1.0f,        0.0f, 1.0f,
            -0.5f, -0.5f, -0.5f,      0.0f,  0.0f, -1.0f,        0.0f, 0.0f,

            -0.5f, -0.5f,  0.5f,      0.0f,  0.0f, 1.0f,         0.0f, 0.0f,
             0.5f, -0.5f,  0.5f,      0.0f,  0.0f, 1.0f,         1.0f, 0.0f,
             0.5f,  0.5f,  0.5f,      0.0f,  0.0f, 1.0f,         1.0f, 1.0f,
             0.5f,  0.5f,  0.5f,      0.0f,  0.0f, 1.0f,         1.0f, 1.0f,
            -0.5f,  0.5f,  0.5f,      0.0f,  0.0f, 1.0f,         0.0f, 1.0f,
            -0.5f, -0.5f,  0.5f,      0.0f,  0.0f, 1.0f,         0.0f, 0.0f,

            -0.5f,  0.5f,  0.5f,     -1.0f,  0.0f,  0.0f,        1.0f, 0.0f,
            -0.5f,  0.5f, -0.5f,     -1.0f,  0.0f,  0.0f,        1.0f, 1.0f,
            -0.5f, -0.5f, -0.5f,     -1.0f,  0.0f,  0.0f,        0.0f, 1.0f,
            -0.5f, -0.5f, -0.5f,     -1.0f,  0.0f,  0.0f,        0.0f, 1.0f,
            -0.5f, -0.5f,  0.5f,     -1.0f,  0.0f,  0.0f,        0.0f, 0.0f,
            -0.5f,  0.5f,  0.5f,     -1.0f,  0.0f,  0.0f,        1.0f, 0.0f,

             0.5f,  0.5f,  0.5f,      1.0f,  0.0f,  0.0f,        1.0f, 0.0f,
             0.5f,  0.5f, -0.5f,      1.0f,  0.0f,  0.0f,        1.0f, 1.0f,
             0.5f, -0.5f, -0.5f,      1.0f,  0.0f,  0.0f,        0.0f, 1.0f,
             0.5f, -0.5f, -0.5f,      1.0f,  0.0f,  0.0f,        0.0f, 1.0f,
             0.5f, -0.5f,  0.5f,      1.0f,  0.0f,  0.0f,        0.0f, 0.0f,
             0.5f,  0.5f,  0.5f,      1.0f,  0.0f,  0.0f,        1.0f, 0.0f,

            -0.5f, -0.5f, -0.5f,      0.0f, -1.0f,  0.0f,        0.0f, 1.0f,
             0.5f, -0.5f, -0.5f,      0.0f, -1.0f,  0.0f,        1.0f, 1.0f,
             0.5f, -0.5f,  0.5f,      0.0f, -1.0f,  0.0f,        1.0f, 0.0f,
             0.5f, -0.5f,  0.5f,      0.0f, -1.0f,  0.0f,        1.0f, 0.0f,
            -0.5f, -0.5f,  0.5f,      0.0f, -1.0f,  0.0f,        0.0f, 0.0f,
            -0.5f, -0.5f, -0.5f,      0.0f, -1.0f,  0.0f,        0.0f, 1.0f,

            -0.5f,  0.5f, -0.5f,      0.0f,  1.0f,  0.0f,        0.0f, 1.0f,
             0.5f,  0.5f, -0.5f,      0.0f,  1.0f,  0.0f,        1.0f, 1.0f,
             0.5f,  0.5f,  0.5f,      0.0f,  1.0f,  0.0f,        1.0f, 0.0f,
             0.5f,  0.5f,  0.5f,      0.0f,  1.0f,  0.0f,        1.0f, 0.0f,
            -0.5f,  0.5f,  0.5f,      0.0f,  1.0f,  0.0f,        0.0f, 0.0f,
            -0.5f,  0.5f, -0.5f,      0.0f,  1.0f,  0.0f,        0.0f, 1.0f
            };

			return data;
		}

		static const std::vector<ui32>& indices()
		{
			static const std::vector<ui32> data = {
                  0,  1,  2,  3,  4,  5,
                 6,  7,  8,  9, 10, 11,
                12, 13, 14, 15, 16, 17,
                18, 19, 20, 21, 22, 23,
                24, 25, 26, 27, 28, 29,
                30, 31, 32, 33, 34, 35
			};

			return data;
		}
	};
	
}