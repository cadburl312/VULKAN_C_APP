#pragma once
#include <cstdint>
#include "Vertex.h"


VertexMap createSphere(double radius);
Vertex vectorFromLatLon(double lat, double lon, double radius);
void printVertexPositionsCSV(const VertexMap& mesh);