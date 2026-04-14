#pragma once

#include "BasicRender.h"
#include "QueueFamilyIndices.h"
#include "utilityFunctions.h"
#include "GalaxyParser.h"

#include "Camera.h"
#include "SpaceRegistry.h"
#include "EngineContext.h"
#include "ControlHandler.h"
#include "VirtualSpaceObject.h"
#include "UniformBufferObject.h"

class GameStateTracker {
	public:
		void initialiseObject();
		GameStateTracker(EngineContext& context);
		void setCameraPositionAroundSpaceObject(std::string spaceObject);
		void actionFrameUpdates(std::vector<ControlOperationStruct> controls);
		void runMainLoop();

	private:
		void calculateVirtualSpaceObjects();
		void buildUniformBuffers();
		BasicRender& render;
		Camera camera{};
		GLFWwindow* window;
		std::unique_ptr<SpaceRegistry> registry;
		ControlHandler controls{};
		std::vector<SpaceObject*> currentStarSystem;
		std::vector<VirtualSpaceObject> virtualSpaceObjects;
		static constexpr double SOLAR_RADIUS_TO_PARSEC = 2.25461e-8;
		static constexpr double EARTH_RADIUS_TO_PARSEC = 2.06701e-10;
		UniformBufferObject ubo{};
};