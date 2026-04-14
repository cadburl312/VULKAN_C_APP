#include "ControlHandler.h"

void ControlHandler::setWindow(GLFWwindow* window)
{
	this->window = window;
}

std::vector<ControlOperationStruct> ControlHandler::generateFrameInputQue()
{
		std::vector<ControlOperationStruct> array;

	if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
	{
		ControlOperationStruct op = { ControlOperationType::CAMERA_TRANSLATION_OPERATION, 1.0, 0.0, 0.0, 0.0 };
		std::cout << "I am not receiving keyboard input";
	}
	if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS)
	{
		listenToMouse = true;
		ControlOperationStruct op = { ControlOperationType::CAMERA_OPERATION_DRAG, 1.0, dragVector_x, dragVector_y, 0.0 };
		//std::cout << "x drag was: " << dragVector_x << "\n";
		//std::cout << "y drag was: " << dragVector_y << "\n";
		array.push_back(op);
		//std::cout << "mouse is being dragged";
	}
	if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_RELEASE)
	{
		listenToMouse = false;
	}

	return array;
}



void ControlHandler::updateMousePosition(double x, double y)
{
	if (listenToMouse) {
		dragVector_x = x - mouse_x;
		dragVector_y = y - mouse_y;
		mouse_x = x;
		mouse_y = y;
		//std::cout << "\nupdating mouse position " << x << " " << y;
	}
}

std::array<double, 2> ControlHandler::getDragVector()
{
	return {dragVector_x, dragVector_y};
}

bool ControlHandler::getListenToDrag()
{
	return listenToMouse;
}





