#pragma once
#include "ControlOpperationTypes.h"
#include <memory>
struct ControlOperationStruct {
	ControlOperationType controlType;
	double magnitude;
	double x_vec;
	double y_vec;
	double z_vec;
};