#include "GalaxyParser.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include "SpaceRegistry.h"
#include "SpaceObject.h"
#include <memory>

void GalaxyParser::parseFile(const std::string& filename ,bool skipHeader)
{
    registry = std::make_unique<SpaceRegistry>();

	std::ifstream file(filename);
	if (!file.is_open()) {
		throw std::runtime_error("The file " + filename + " failed to open");
	}
    int commaIndexes[5] = { 0,0,0,0,0 };
    std::string myStr;
    

    while (std::getline(file, myStr)) {
        if (skipHeader) {
            skipHeader = false;
            continue;
        }

        registry->registryUploadNoThreadSaftey(std::make_unique<SpaceObject>(myStr));
        // add to space registry
    }
    registry->printRegistryDebugMetrics();
    registry->registryQuerySpaceObject("5853498713190525696")->debugPrint();

    file.close();
	return;
}

std::unique_ptr<SpaceRegistry> GalaxyParser::transferRegistry()
{
    return std::move(registry);
}
