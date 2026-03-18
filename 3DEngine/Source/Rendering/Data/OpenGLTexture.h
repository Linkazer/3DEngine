#pragma once
#include <Rendering\Data\Texture.h>
#include <Engine\AssetLoader\TextureLoadedData.h>

struct OpenGLTexture : public Texture
{
public :
	unsigned int textureID;

	void LoadTexture(const TextureLoadedData& loadedData) override;
};