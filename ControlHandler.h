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
		std::array<double, 2> getDragVector();
		bool getListenToDrag();
private:
	GLFWwindow* window;
	//void cursor_position_callback(GLFWwindow* window, double xpos, double ypos);
	double mouse_x;
	double mouse_y;
	double dragVector_x;
	double dragVector_y;
	bool listenToMouse = false;

};