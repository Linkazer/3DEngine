#pragma once
#include <concepts>

#include <Rendering\Common\Data\Texture.h>
#include <Engine\AssetManagement\AssetLoader\Common\Data\MaterialLoadedData.h>

template <class TextureType>
	requires std::derived_from<TextureType, Texture>
class Material
{
public :
	Material() = default;
	virtual ~Material() = default;

	virtual void LoadMaterial(const MaterialLoadedData& loadedData) = 0;

	virtual void SetAlbedoTexture(TextureType* nAlbedoTexture) = 0;
	virtual const TextureType& GetTexture() const = 0;
};