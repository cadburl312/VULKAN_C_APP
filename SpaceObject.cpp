#include "SpaceObject.h"
#include "SpaceRegistry.h"
#include <stdexcept>
#include <string>
#include <iostream>
#include <limits>
#include <iomanip>


SpaceObject::SpaceObject(const std::string& buildString)
{
    int commaIndexes[10] = { 0,0,0,0,0,0,0,0 };
    int commaIndex = 0; 

    for (size_t i = 0; i < buildString.length(); ++i) {
        if (buildString[i] == ',') {
            if (commaIndex >= 9) {
                std::cout << "format wrong";
                
                throw std::runtime_error("the build string" + buildString + " is incorrectly formatted");
            }
            commaIndexes[commaIndex] = i;
            commaIndex++;
        }
    }

    try {
        this->objectName = buildString.substr(0, commaIndexes[0]);
        this->object_id = buildString.substr(0, commaIndexes[0]);        
        this->global_x = std::stod(buildString.substr(commaIndexes[0] + 1, commaIndexes[1] - commaIndexes[0] - 1));
        this->global_y = std::stod(buildString.substr(commaIndexes[1] + 1, commaIndexes[2] - commaIndexes[1] - 1));
        this->global_z = std::stod(buildString.substr(commaIndexes[2] + 1, commaIndexes[3] - commaIndexes[2] - 1));
        this->mass = std::stod(buildString.substr(commaIndexes[3] + 1, commaIndexes[4] - commaIndexes[3] - 1));
        this->parent = nullptr;
        this->radius = std::stod(buildString.substr(commaIndexes[4] + 1, commaIndexes[5] - commaIndexes[4] - 1));
        this->starTemp = std::stod(buildString.substr(commaIndexes[5] + 1, commaIndexes[6] - commaIndexes[5] - 1));
        this->isSolid = buildString.substr(commaIndexes[6] + 1, commaIndexes[7] - commaIndexes[6] - 1).compare("True");
        this->parentId = buildString.substr(commaIndexes[7] + 1, commaIndexes[8] - commaIndexes[7] - 1);
        this->isStar = buildString.substr(commaIndexes[8] + 1, buildString.length() - commaIndexes[8] - 1).compare("True") == 0;
        this->velocity_x = 0;
        this->velocity_y = 0;
        this->velocity_z = 0;


    }
    catch (const std::invalid_argument& e) {
        std::cout << "Not a valid number: " << e.what() << "\n";
    }
    catch (const std::out_of_range& e) {
        std::cout << "Number too big: " << e.what() << "\n";
    }
}

double SpaceObject::getX()
{
    return global_x;
}

double SpaceObject::getY()
{
    return global_y;
}

double SpaceObject::getZ()
{
    return global_z;
}

double SpaceObject::getRadius()
{
    return radius;
}

double SpaceObject::getTemp()
{
    return starTemp;
}

std::string SpaceObject::getId()
{
    return object_id;
}

bool SpaceObject::getIsStar()
{
    return isStar;
}

void SpaceObject::debugPrint() {
    std::cout << std::fixed << std::setprecision(16);
    std::cout << "Object Name: " << objectName << "\n";
    std::cout << "Object ID: " << object_id << "\n";
    std::cout << "Mass: " << mass << "\n";

    std::cout << "Velocity X: " << velocity_x << "\n";
    std::cout << "Velocity Y: " << velocity_y << "\n";
    std::cout << "Velocity Z: " << velocity_z << "\n";

    std::cout << "Global X: " << global_x << "\n";
    std::cout << "Global Y: " << global_y << "\n";
    std::cout << "Global Z: " << global_z << "\n";

    std::cout << "Parent ID: " << parentId << "\n";

    if (parent)
        std::cout << "Parent Object: " << parent->objectName << "\n";
    else
        std::cout << "Parent Object: None\n";

    std::cout << "Is Star: " << (isStar ? "true" : "false") << "\n";
    std::cout << "Radius: " << radius << "\n";
    std::cout << "Star Temperature: " << starTemp << "\n";
    std::cout << "Is Solid: " << (isSolid ? "true" : "false") << "\n";
    std::cout << "-----------------------------\n";
}
 