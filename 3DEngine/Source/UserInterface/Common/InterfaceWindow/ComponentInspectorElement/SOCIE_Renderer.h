#pragma once

#include <UserInterface\Common\Inspector\InspectorComponentElement.h>
#include <Engine\Scene\SceneObjects\Components\SOC_Renderer.h>

class SOCIE_Renderer : public InspectorComponentElementImplementation<SOC_Renderer>
{
public:
	~SOCIE_Renderer() override = default;

	std::string GetComponentName() override;

	void OnRender(InterfaceContext& context, SOC_Renderer& component) override;
};

