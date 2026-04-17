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
		array.push_back(op);
		std::cout << "I am not receiving keyboard input";
	}
	if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS) {
		
		ControlOperationStruct op = { ControlOperationType::MOUSE_RAY_CAST, 1.0, mouse_x, mouse_y, 0.0 };
		array.push_back(op);
	}
	if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS)
	{
		listenToMouse = true;
		//ControlOperationStruct op = { ControlOperationType::CAMERA_OPERATION_DRAG, 1.0, dragVector_x, dragVector_y, 0.0 };
		//std::cout << "x drag was: " << dragVector_x << "\n";
		//std::cout << "y drag was: " << dragVector_y << "\n";
		//array.push_back(op);
		//std::cout << "mouse is being dragged";
	}
	if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_RELEASE)
	{
		listenToMouse = false;
	}

	return array;
}



void ControlHandler::updateMousePosition(double x, double y)
{
	moveCamera.clear();


	if (listenToMouse) {
		dragVector_x = fmod(x - mouse_x, 5);
		dragVector_y = fmod(y - mouse_y, 5);

		std::cout << "\nupdating mouse position " << x << " " << y;
		ControlOperationStruct op = { ControlOperationType::CAMERA_OPERATION_DRAG, 1.0, dragVector_x, dragVector_y, 0.0 };
		moveCamera.push_back(op);
	}
	mouse_x = x;
	mouse_y = y;
}

void ControlHandler::cameraScrollWheel(bool forward)
{
	double scale = 0;
	if (forward) {
		scale = 60;
	}
	else {
		scale = -60;
	}
	ControlOperationStruct op = { ControlOperationType::CAMERA_OPERATION_ZOOM, scale,0,0,0 };
	moveCamera.push_back(op);
}

std::array<double, 2> ControlHandler::getDragVector()
{
	return {dragVector_x, dragVector_y};
}

bool ControlHandler::getListenToDrag()
{
	return listenToMouse;
}

std::vector<ControlOperationStruct> ControlHandler::getMoveCamera()
{
	return moveCamera;
}

void ControlHandler::clearMoveCamera()
{
	moveCamera.clear();
}







