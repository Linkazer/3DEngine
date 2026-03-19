#pragma once
#include <Rendering\Common\Data\Texture.h>
#include <Engine\AssetManagement\AssetLoader\Common\Data\TextureLoadedData.h>

struct OpenGLTexture : public Texture
{
public :
	unsigned int glId;

	void LoadTexture(const TextureLoadedData& loadedData) override;
};