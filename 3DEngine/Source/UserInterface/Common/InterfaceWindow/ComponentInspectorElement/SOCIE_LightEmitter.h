#pragma once
#include <string>

#include <UserInterface\Common\Inspector\InspectorComponentElement.h>
#include <Engine\Scene\SceneObjects\Components\SOC_LightEmitter.h>

class SOCIE_LightEmitter : public InspectorComponentElementImplementation<SOC_LightEmitter>
{
public :
	~SOCIE_LightEmitter() override = default;
	void OnRender(InterfaceContext& context, SOC_LightEmitter& component) override;
	std::string GetComponentName() override;

private :
	std::string lightTypeNames[3] = {"Directionnal", "Point", "Spot" };
};

