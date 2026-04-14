#pragma once
#pragma once

class VirtualSpaceObject {
public:
    // Constructor
    VirtualSpaceObject(double x, double y, double z, double radius,
        double temp, int textureId);

    // Getters
    double getX() const;
    double getY() const;
    double getZ() const;
    double getRadius() const;
    double getTemp() const;
    int getTextureId() const;

    // Setters
    void setX(double value);
    void setY(double value);
    void setZ(double value);
    void setRadius(double value);
    void setTemp(double value);
    void setTextureId(int value);

    void debugPrint();

private:
    double x;
    double y;
    double z;
    double radius;
    double temp;
    int textureId;
};