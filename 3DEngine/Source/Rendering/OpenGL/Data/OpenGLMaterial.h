#pragma once

#include <Rendering\Common\Data\Material.h>
#include <Rendering\OpenGL\Data\OpenGLTexture.h>

class OpenGLMaterial : public Material<OpenGLTexture>
{
public :
	OpenGLMaterial() = default;
	~OpenGLMaterial() override = default;

	void LoadMaterial(const MaterialLoadedData& loadedData) override;

	void SetAlbedoTexture(OpenGLTexture* nAlbedoTexture) override;

	const OpenGLTexture* GetAlbedoTexture() const override;
	void SetSpecularMap(OpenGLTexture* nSpecularMap) override;
	const OpenGLTexture* GetSpecularMap() const override;
	void SetNormalMap(OpenGLTexture* nNormalMap) override;
	const OpenGLTexture* GetNormalMap() const override;
	void SetShininess(float nShininess) override;
	float GetShininess() const override;

private :
	OpenGLTexture* albedoTexture = nullptr;
	OpenGLTexture* specularMap = nullptr;
	OpenGLTexture* normalMap = nullptr;
	float shininess;
};

