#include "SpaceRegistry.h"
#include <iostream>
void SpaceRegistry::registryUploadNoThreadSaftey(std::unique_ptr<SpaceObject> object)
{
	this->spaceRegistry.emplace(object.get()->getId(), std::move(object));
}

void SpaceRegistry::registryDeleteNoThreadSaftey(std::string objectId)
{
	spaceRegistry.erase(objectId);
}

void SpaceRegistry::printRegistryDebugMetrics()
{
	std::cout << "size of this obejct is " << this->spaceRegistry.size();
}

SpaceObject* SpaceRegistry::registryQuerySpaceObject(std::string objectId)
{
	auto it = spaceRegistry.find(objectId);
	if (it != spaceRegistry.end()) {
		return it->second.get();
	}

	return nullptr;
}
