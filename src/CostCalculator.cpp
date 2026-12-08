#include "CostCalculator.h"
#include <algorithm>
#include <stdexcept>
#include <cmath>
double CostCalculator::calculateTotalCost(const Device& device, int horizon) {
    const double life = device.getLifespan();
    // Keep the original Java loop and operation order, including partial cycles.
    if (!(life > 0)) throw std::invalid_argument("Lifespan must be positive.");
    double totalCost = 0;
    unsigned long long cycles = 0;
    for (double time = 0; time < horizon; time += life) {
        // Prevent a frozen UI on pathological input; ordinary calculations are unchanged.
        if (++cycles > 10000000 || time + life <= time)
            throw std::invalid_argument("Lifespan is too small for the comparison period.");
        double serviceYears = std::min(life, horizon - time);
        double uncoveredYears = std::max(0.0, serviceYears - device.getWarrantyYears());
        totalCost += device.getInitialCost() + device.getAnnualMaintenance() * uncoveredYears;
    }
    return totalCost;
}
