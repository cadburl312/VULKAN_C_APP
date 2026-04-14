#pragma once

#include <unordered_map>
#include "SpaceObject.h"
#include <memory>

class SpaceRegistry {

public:
	void registryUploadNoThreadSaftey(std::unique_ptr<SpaceObject> object);
	void registryDeleteNoThreadSaftey(std::string objectId);
	void printRegistryDebugMetrics();
	SpaceObject* registryQuerySpaceObject(std::string objectId);
private:
	std::unordered_map<std::string, std::unique_ptr<SpaceObject>> spaceRegistry;
};