#pragma once
#include <string>
#include <memory>
#include "SpaceRegistry.h"

class GalaxyParser { //TODO I THINK THESE SHOULD JUST BE STATIC FUNCTIONS

	std::unique_ptr<SpaceRegistry> registry;

public:
	void parseFile(const std::string& filename, bool skipHeader);
	std::unique_ptr<SpaceRegistry> transferRegistry();
private:

};