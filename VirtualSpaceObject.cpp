#include "VirtualSpaceObject.h"
#include <iostream>
#include <iomanip>

VirtualSpaceObject::VirtualSpaceObject(double x, double y, double z, double radius,
    double temp, int textureId)
    : x(x), y(y), z(z), radius(radius), temp(temp), textureId(textureId)
{
}

double VirtualSpaceObject::getX() const { return x; }
double VirtualSpaceObject::getY() const { return y; }
double VirtualSpaceObject::getZ() const { return z; }
double VirtualSpaceObject::getRadius() const { return radius; }
double VirtualSpaceObject::getTemp() const { return temp; }
int VirtualSpaceObject::getTextureId() const { return textureId; }


void VirtualSpaceObject::setX(double value) { x = value; }
void VirtualSpaceObject::setY(double value) { y = value; }
void VirtualSpaceObject::setZ(double value) { z = value; }
void VirtualSpaceObject::setRadius(double value) { radius = value; }
void VirtualSpaceObject::setTemp(double value) { temp = value; }
void VirtualSpaceObject::setTextureId(int value) { textureId = value; }

void VirtualSpaceObject::debugPrint()
{
    std::cout << std::fixed << std::setprecision(16); // adjust precision as needed

    std::cout << "VirtualSpaceObject Debug Info:\n";
    std::cout << "-----------------------------\n";
    std::cout << "Position: (" << x << ", " << y << ", " << z << ")\n";
    std::cout << "Radius: " << radius << "\n";
    std::cout << "Temperature: " << temp << "\n";
    std::cout << "Texture ID: " << textureId << "\n";
    std::cout << "-----------------------------\n";
}
