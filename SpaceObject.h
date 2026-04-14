#pragma once
#include <string>

class SpaceRegistry;


class SpaceObject {
public:
	SpaceObject(const std::string& buildString);
	double getX();
	double getY();
	double getZ();
	double getRadius();
	double getTemp();
	std::string getId();
	bool getIsStar();
	void debugPrint();


private:
	std::string objectName;
	std::string object_id;
	double mass;
	double velocity_x;
	double velocity_y;
	double velocity_z;
	SpaceObject* parent;
	std::string parentId;
	double global_x;
	double global_y;
	double global_z;
	bool isStar;
	double radius;
	double starTemp;
	bool isSolid;
};