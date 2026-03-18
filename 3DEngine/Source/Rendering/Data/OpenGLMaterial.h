#pragma once
#include <Rendering\Data\Material.h>
#include <Rendering\Data\OpenGLTexture.h>

class OpenGLMaterial : public Material<OpenGLTexture>
{
public :
	OpenGLMaterial() = default;
	~OpenGLMaterial() override = default;

	void LoadMaterial(const MaterialLoadedData& loadedData) override;

	void SetAlbedoTexture(OpenGLTexture* nAlbedoTexture) override;
	const OpenGLTexture& GetTexture() const override;

private :
	OpenGLTexture* albedoTexture = nullptr;
};

