#pragma once
#include <array>
#include <glm/glm.hpp>
#include "UniformBufferObject.h"
#include "VirtualSpaceObject.h"
class Camera {
	public:
		void centerCameraAt(std::array<double, 3> positionVector);
		void performCameraRotation(double xVec, double yVec);
		std::array<double, 3> getPosition();
		double getFocusX();
		double getFocusY();
		double getFocusZ();
		std::array<double, 3> getAngleVector();
		void setCameraPosition(std::array<double, 3> cameraPos);
		void setCameraFocusPoint(std::array<double, 3> cameraFocusPos);
		void setCameraAngle(std::array<double, 3> cameraAngle);
		void performCameraRotation(double frameTime, double resolutionScaler, double changeX, double changeY);
		void printCameraPosition();
		void performZoom(double scalingFactor);
		void performMouseClickRayCast(UniformBufferObject &ubo, std::vector<VirtualSpaceObject> &virtualSpaceObjects, int x, int y);

	private:
		double x;
		double y;
		double z;

		double angleX;
		double angleY;
		double angleZ;

		double alpha;
		double beta;

		double x_focus_point;
		double y_focus_point;
		double z_focus_point;
};
