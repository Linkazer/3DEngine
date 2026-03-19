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
	virtual const TextureType* GetAlbedoTexture() const = 0;

	virtual void SetSpecularMap(TextureType* nSpecularMap) = 0;
	virtual const TextureType* GetSpecularMap() const = 0;

	virtual void SetNormalMap(TextureType* nNormalMap) = 0;
	virtual const TextureType* GetNormalMap() const = 0;

	virtual void SetShininess(float nShininess) = 0;
	virtual float GetShininess() const = 0;
};