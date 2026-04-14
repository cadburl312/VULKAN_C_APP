#pragma once

class RenderSpaceObject {
public:
    RenderSpaceObject(double x, double y, double z,
        bool isStar,
        double radius,
        double starTemp)
        : global_x(x),
        global_y(y),
        global_z(z),
        isStar(isStar),
        radius(radius),
        starTemp(starTemp)
    {
    }

    // Getters
    double getX() const { return global_x; }
    double getY() const { return global_y; }
    double getZ() const { return global_z; }

    bool getIsStar() const { return isStar; }
    double getRadius() const { return radius; }
    double getStarTemp() const { return starTemp; }

    // Setters
    void setX(double x) { global_x = x; }
    void setY(double y) { global_y = y; }
    void setZ(double z) { global_z = z; }

    void setIsStar(bool v) { isStar = v; }
    void setRadius(double r) { radius = r; }
    void setStarTemp(double t) { starTemp = t; }

private:
    double global_x;
    double global_y;
    double global_z;

    bool isStar;
    double radius;
    double starTemp;
};