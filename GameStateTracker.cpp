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
	uiRender(context.uiRenderer),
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
	createSyncObjects();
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

		drawFrame();
		
		//render.drawFrame();
		
		//uiRender.drawFrame();
		
		//calculateVirtualSpaceObjects();
		buildUniformBuffers();
		render.updateUniformBuffer(ubo);
		
		//Update game state, will need to be parallelised with drawFrame in future...

	}
}


void GameStateTracker::drawFrame()
{
	// --- CPU sync (previous frame)
	vkWaitForFences(device, 1, &inFlightFence, VK_TRUE, UINT64_MAX);
	vkResetFences(device, 1, &inFlightFence);

	// --- Acquire swapchain image
	uint32_t imageIndex;
	vkAcquireNextImageKHR(
		device,
		swapChain,
		UINT64_MAX,
		imageReadySemaphore,
		VK_NULL_HANDLE,
		&imageIndex
	);

	// --- Reset ONE shared command buffer
	VkCommandBuffer cmd = uiRender.getCommandBuffer();
	vkResetCommandBuffer(cmd, 0);

	// --- Record BOTH passes into SAME command buffer
	
	render.recordCommandBuffer(cmd, imageIndex);   // 3D FIRST
	uiRender.recordCommandBuffer(cmd, imageIndex);  // UI SECOND (on top)
	
	

	// --- Submit ONE time
	VkSubmitInfo submitInfo{};
	submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;

	VkSemaphore waitSemaphores[] = { imageReadySemaphore };
	VkPipelineStageFlags waitStages[] = { VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT };

	submitInfo.waitSemaphoreCount = 1;
	submitInfo.pWaitSemaphores = waitSemaphores;
	submitInfo.pWaitDstStageMask = waitStages;

	submitInfo.commandBufferCount = 1;
	submitInfo.pCommandBuffers = &cmd;

	VkSemaphore signalSemaphores[] = { RenderFinishedSemaphore };
	submitInfo.signalSemaphoreCount = 1;
	submitInfo.pSignalSemaphores = signalSemaphores;

	// --- Submit
	VkResult result = vkQueueSubmit(graphicsQueue, 1, &submitInfo, inFlightFence);
	if (result != VK_SUCCESS) {

		throw std::runtime_error("failed to submit draw command buffer!");
	}

	// --- Present ONCE
	VkPresentInfoKHR presentInfo{};
	presentInfo.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;

	presentInfo.waitSemaphoreCount = 1;
	presentInfo.pWaitSemaphores = signalSemaphores;

	VkSwapchainKHR swapChains[] = { swapChain };
	presentInfo.swapchainCount = 1;
	presentInfo.pSwapchains = swapChains;
	presentInfo.pImageIndices = &imageIndex;

	vkQueuePresentKHR(presentQueue, &presentInfo);
}

void GameStateTracker::createSyncObjects()
{
	VkSemaphoreCreateInfo semaphoreInfo{};
	semaphoreInfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;

	VkFenceCreateInfo fenceInfo{};
	fenceInfo.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
	fenceInfo.flags = VK_FENCE_CREATE_SIGNALED_BIT;

	if (vkCreateSemaphore(device, &semaphoreInfo, nullptr, &imageReadySemaphore) != VK_SUCCESS) {
		throw std::runtime_error("failed to create semaphore");
	}
	if (vkCreateSemaphore(device, &semaphoreInfo, nullptr, &RenderFinishedSemaphore) != VK_SUCCESS) {
		throw std::runtime_error("failed to create semaphore");
	}
	if (vkCreateFence(device, &fenceInfo, nullptr, &inFlightFence) != VK_SUCCESS) {
		throw std::runtime_error("failed to create semaphore");
	}
}

void GameStateTracker::setGraphicsQueue(VkQueue graphicsQueue)
{
	this->graphicsQueue = graphicsQueue;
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
void GameStateTracker::setDevice(VkDevice device)
{
	this->device = device;
}
void GameStateTracker::setSwapChain(VkSwapchainKHR swapChain)
{
	this->swapChain = swapChain;
}
void GameStateTracker::setPresentQueue(VkQueue presentQueue)
{
	this->presentQueue = presentQueue;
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