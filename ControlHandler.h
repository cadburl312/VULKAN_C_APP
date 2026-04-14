#pragma once
#include <GLFW/glfw3.h>
#include <iostream>
#include <array>
#include <vector>
#include "ControlHandler.h"
#include "ControlOpperationStruct.h"

class ControlHandler {
	public:
		void setWindow(GLFWwindow* window);
		std::vector<ControlOperationStruct> generateFrameInputQue();
		void updateMousePosition(double x, double y);
		void cameraScrollWheel(bool forward);
		std::array<double, 2> getDragVector();
		bool getListenToDrag();
		std::vector<ControlOperationStruct> getMoveCamera();
		void clearMoveCamera();

private:
	GLFWwindow* window;
	//void cursor_position_callback(GLFWwindow* window, double xpos, double ypos);
	double mouse_x;
	double mouse_y;
	double dragVector_x;
	double dragVector_y;
	bool listenToMouse = false;
	std::vector<ControlOperationStruct> moveCamera;

};