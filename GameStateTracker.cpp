#include "GameStateTracker.h"
#include <vector>
#include "SphereMesh.h"
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/gtc/matrix_transform.hpp>  
#include <cmath>
#define MY_CONSTANT 5.080147329916684e-06

void cursorPositionCallback(GLFWwindow* window, double xpos, double ypos);
void scrollCallback(GLFWwindow* window, double xoffset, double yoffset);


void GameStateTracker::initialiseObject()
{
	if (window == nullptr) {
		throw std::runtime_error("engine context has not been correctly provided");
	}
	camera.centerCameraAt({ 0,0,0 });
	controls.setWindow(window);
	glfwSetWindowUserPointer(window, &controls);
	glfwSetCursorPosCallback(window, cursorPositionCallback);
	glfwSetScrollCallback(window, scrollCallback);
	GalaxyParser parser;
	parser.parseFile("solarSystemMap.csv", true);
	registry = parser.transferRegistry();
	setCameraPositionAroundSpaceObject("5853498713190525696");
	camera.printCameraPosition();
}

GameStateTracker::GameStateTracker(EngineContext& context)
	: render(context.renderer),
	window(context.window)
{
}

void GameStateTracker::setCameraPositionAroundSpaceObject(std::string spaceObject)
{
	SpaceObject* objectToTrack = registry->registryQuerySpaceObject(spaceObject);
	std::array<double, 3> objectPos = { objectToTrack->getX(),objectToTrack->getY(),objectToTrack->getZ()};

	camera.setCameraFocusPoint({ 1000,1000,1000 });
	camera.setCameraPosition({1000,1000,-200 });

	//populate current star system
	int planetCount = 0;
	std::string planetSubName = "5853498713190525696P";
	while (true) {
		std::string planetId = planetSubName + std::to_string(planetCount);
		SpaceObject* planet = registry->registryQuerySpaceObject(planetId);
		if (planet == nullptr) {
			break;
		}
		currentStarSystem.push_back(planet);
		planetCount++;
	}

	SpaceObject* planet = registry->registryQuerySpaceObject("5853498713190525696");
	currentStarSystem.push_back(planet);

}

void GameStateTracker::actionFrameUpdates(std::vector<ControlOperationStruct> frameInputs)
{
	for (auto& input : frameInputs) {
		switch(input.controlType) {
		case ControlOperationType::CAMERA_OPERATION_DRAG:
			camera.performCameraRotation(0.6, 1, input.x_vec, input.y_vec);
			//camera.printCameraPosition();
			break;
		case ControlOperationType::CAMERA_OPERATION_ZOOM:
			camera.performZoom(input.magnitude);
			break;
		
		case ControlOperationType::MOUSE_RAY_CAST:
			camera.performMouseClickRayCast(ubo, virtualSpaceObjects, input.x_vec, input.y_vec);
			break;
		}
		
	}

	//camera.performCameraRotation(0.04, 1, 1, 1);
}


void GameStateTracker::runMainLoop()
{
	render.CheckInit();
	//temp add here


	//temp added here
	//printVertexPositionsCSV(sphereMap);
	calculateVirtualSpaceObjects();
	buildUniformBuffers();
	render.updateUniformBuffer(ubo);

	while (!glfwWindowShouldClose(window)) {

		//std::cout << "I got past writing the buffer to memory";
		
		glfwPollEvents();
		actionFrameUpdates(controls.generateFrameInputQue());
		actionFrameUpdates(controls.getMoveCamera());
		controls.clearMoveCamera();
		
		render.drawFrame();
		//calculateVirtualSpaceObjects();
		buildUniformBuffers();
		render.updateUniformBuffer(ubo);
		//Update game state, will need to be parallelised with drawFrame in future...

	}
}

void GameStateTracker::calculateVirtualSpaceObjects()
{
	virtualSpaceObjects.clear();
	double x = 0;
	double y = 0;
	double z = 0;
	SpaceObject* star = currentStarSystem[currentStarSystem.size() - 1];


	for (int i = 0; i < currentStarSystem.size(); i++) {
		SpaceObject* obj = currentStarSystem[i];
		double radius = 0;
		
		if (obj->getIsStar()) {
			
			radius = 700 * obj->getRadius();
			x = 1000;
			y = 1000;
			z = 1000;
		}
		else {
			radius = obj->getRadius() * 40;
			x = 1000 + (obj->getX() - star->getX()) * ((1000 / 5) / MY_CONSTANT);
			y = 1000 + (obj->getY() - star->getY()) * ((1000 / 5) / MY_CONSTANT);
			z = 1000 + (obj->getZ() - star->getZ()) * ((1000 / 5) / MY_CONSTANT);
			if (x > 1000) {
				x = 100;
				y = 1000;
				z = 100;
			}
			
		}
		VirtualSpaceObject virtualPlanet(x, y, z, radius, obj->getTemp(), i);
		virtualPlanet.debugPrint();
		virtualSpaceObjects.push_back(virtualPlanet);
	    

		//if (atan(obj->getRadius() / glm::length(distance)) >= 0.0872665) {
		//	VirtualSpaceObject virtualPlanet(obj->getX(), obj->getY(), obj->getZ(), obj->getRadius(), obj->getTemp(), i);
		//	virtualSpaceObjects.push_back(virtualPlanet);
		//	virtualPlanet.debugPrint();
		//}
		//else {
		//	double virtualRadius = glm::length(distance) * tan(0.0872665);
		//	VirtualSpaceObject virtualPlanet(obj->getX(), obj->getY(), obj->getZ(), virtualRadius, obj->getTemp(), i);
		//	virtualSpaceObjects.push_back(virtualPlanet);
		//	virtualPlanet.debugPrint();
		//}
	}
	//exit(1);
	
}

void GameStateTracker::buildUniformBuffers()
{
	double fov = 1.61986;               // 45° vertical FOV
	double aspect = double(800) / double(600);          // viewport aspect ratio
	//double near = 0.1;  // normal world units
	//double far = 100.0; // normal world units
	double near = 10;//0.2f * 0.000242407f;             // just in front of camera
	double far = 4000; //20.0f * 0.000242407f;            // far enough to see all objects
	
	glm::mat4 proj = glm::perspective(fov, aspect, near, far);
	proj[1][1] *= -1;
	
	ubo.proj = proj;

	//ubo.proj = glm::mat4(1.0f);
	glm::vec3 cameraPos = glm::vec3(camera.getPosition()[0], camera.getPosition()[1], camera.getPosition()[2]);

	//glm::vec3 forward = glm::vec3(camera.getFocusX(), camera.getFocusY(), camera.getFocusZ()); // +Z
	glm::vec3 forward = glm::vec3(camera.getFocusX() - camera.getPosition()[0], camera.getFocusY() - camera.getPosition()[1], camera.getFocusZ() - camera.getPosition()[2]); // +Z
	glm::vec3 target = cameraPos + forward;

	glm::vec3 right = glm::normalize(glm::cross(forward, glm::vec3(0, 1, 0)));
	glm::vec3 up = glm::cross(right, forward);

	//glm::vec3 viewMatrixsTranslation(camera.getPosition()[0] * -1, camera.getPosition()[1] * -1, camera.getPosition()[2] * -1);
	//ubo.view = glm::translate(glm::mat4(1.0f), viewMatrixsTranslation);

	ubo.view = glm::lookAt(
		cameraPos,
		glm::vec3(1000,1000,1000),
		up
	);
	//ubo.view = glm::mat4(1.0f);

	for (int i = 0; i < virtualSpaceObjects.size(); i++) {
		float radiusMag = 1;
		if (virtualSpaceObjects[i].getTemp() > 0) {
			radiusMag = 1;
		}
		glm::vec3 position(virtualSpaceObjects[i].getX(), virtualSpaceObjects[i].getY(), virtualSpaceObjects[i].getZ());
		double radius = virtualSpaceObjects[i].getRadius();
		ubo.models[i] = glm::translate(glm::mat4(1.0f), position)
			* glm::scale(glm::mat4(1.0f), glm::vec3(radius * radiusMag));
	}
	//std::cout << "camera pos:" << camera.getPosition()[0] << camera.getPosition()[1] << camera.getPosition()[2];
	//glm::vec4 testVertex(-0.282843f, -0.739104f, 0.117157f, 1.0f);
	//for (int i = 0; i < 6; i++) {
	//	std::cout << "\nthis is for object" << i << ":\n";
	//	if (!virtualSpaceObjects.empty()) {
	//		virtualSpaceObjects[i].debugPrint(); //ubo.proj * ubo.view *
	//		glm::vec4 clip =  ubo.models[i] * testVertex;
	//		std::cout << "Clip-space: "
	//			<< clip.x << ", " << clip.y << ", " << clip.z << ", " << clip.w << "\n";

	//		glm::vec3 ndc = glm::vec3(clip) / clip.w;
	//		std::cout << "NDC: " << ndc.x << ", " << ndc.y << ", " << ndc.z << "\n";
	//	}
	//}

	//exit(1);

	//printUniformBufferObject(ubo, virtualSpaceObjects.size());
	//exit(1);
}
//ubo.models[i] = glm::translate(glm::mat4(1.0f), position)
//* glm::scale(glm::mat4(1.0f), glm::vec3(radius));


void cursorPositionCallback(GLFWwindow* window, double xpos, double ypos)
{
	ControlHandler* controls = (ControlHandler*) glfwGetWindowUserPointer(window);
	//controls.cursorPositionCallback(xpos, ypos);
	controls->updateMousePosition(xpos, ypos);
}

void scrollCallback(GLFWwindow* window, double xoffset, double yoffset)
{
	// yoffset > 0 → scroll up (forward)
	// yoffset < 0 → scroll down (backward)
	ControlHandler* controls = (ControlHandler*)glfwGetWindowUserPointer(window);

	if (yoffset > 0) {
		controls->cameraScrollWheel(true);
	}
	else if (yoffset < 0) {
		controls->cameraScrollWheel(false);
	}
}