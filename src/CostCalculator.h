#pragma once
#include "Device.h"
class CostCalculator {
public:
    static double calculateTotalCost(const Device& device, int horizon);
};
