#include "SphereMesh.h"
#include <cmath>
#include <iostream>
#include <fstream>
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif


VertexMap createSphere(double radius) // using 64 * 64 
{
	VertexMap vertexMap;
	double latDeg;
	double lonDeg;
	for (uint32_t lon = 0; lon <= 64; lon++) {
		for (uint32_t lat = 0; lat <= 64; lat++) {
			double latRep = (double)lat;
			double lonRep = (double)lon;

			latDeg = (-90.0 + ((180.0 / 64.0) * latRep));
			lonDeg = -180.0 + ((360.0 / 64.0) * lonRep);


			Vertex v1 = vectorFromLatLon(latDeg, lonDeg, radius);
			latDeg = (-90.0 + ((180.0 / 64.0) * latRep));
			lonDeg = (-180.0 + ((360.0 / 64.0) * (lonRep +1.0)));
			Vertex v2 = vectorFromLatLon(latDeg, lonDeg, radius);
			latDeg = (-90.0 + ((180.0 / 64.0) * (latRep +1.0)));
			lonDeg = (-180.0+ ((360.0 / 64.0) * lonRep));
			Vertex v3 = vectorFromLatLon(latDeg, lonDeg, radius);
			latDeg = (-90.0 + ((180.0 / 64.0) * (latRep + 1.0)));
			lonDeg = (-180.0 + ((360.0 / 64.0) * (lonRep + 1.0)));
			Vertex v4 = vectorFromLatLon(latDeg, lonDeg, radius);
			// v2
			// v3
			// v4
			uint32_t baseIndex = (uint32_t) vertexMap.vertices.size();
			vertexMap.vertices.push_back(v1);
			vertexMap.vertices.push_back(v2);
			vertexMap.vertices.push_back(v3);
			vertexMap.vertices.push_back(v4);

			//triange 1
			vertexMap.indices.push_back(baseIndex);
			vertexMap.indices.push_back(baseIndex + 2);
			vertexMap.indices.push_back(baseIndex + 1);
			//triange 2
			vertexMap.indices.push_back(baseIndex + 1);
			vertexMap.indices.push_back(baseIndex + 2);
			vertexMap.indices.push_back(baseIndex + 3);
		}
	}
	return vertexMap;
}

Vertex vectorFromLatLon(double lat, double lon, double radius) {


	
	if (lon > 180) { lon = 180.0; }
	if (lat > 90) { lat = 90.0; }
	double latRad = lat * M_PI / 180.0;
	double lonRad = lon * M_PI / 180.0;
	double x = radius * cos(latRad) * sin(lonRad);
	double y = radius * sin(latRad);
	double z = radius * cos(lonRad) * cos(latRad);
	return {
		glm::vec3(x,y,z + 0.5),
		glm::normalize(glm::vec3(x,y,z)),
		glm::vec2((lat + 90.0) / 180.0, (lon + 180) / 360)
	};
}

void printVertexPositionsCSV(const VertexMap& mesh) {
	std::ofstream file("debug.csv");

	if (!file.is_open()) {
		std::cerr << "Error: Could not open debug.csv for writing.\n";
		return;
	}

	// Optional: fixed precision for readability
	file << std::fixed;
	file.precision(6);

	for (const auto& v : mesh.vertices) {
		file << v.position.x << ","
			<< v.position.y << ","
			<< v.position.z << "\n";
	}

	file.close(); // optional; destructor will close automatically
}




//vertex triangle definition order
// 1   2
//
// 3   4

//1 -> 3 -> 2 
//2 -> 3 -> 4