#include "EnvironmentalCalculator.h"
#include <stdexcept>
int EnvironmentalCalculator::estimateDisposals(bool replacing, double lifespan, int horizon) {
    if (!replacing) return 0;
    if (!(lifespan > 0)) throw std::invalid_argument("Lifespan must be positive.");
    int disposals = 1;
    for (double time = lifespan; time < horizon; time += lifespan) {
        if (disposals >= 10000000 || time + lifespan <= time)
            throw std::invalid_argument("Lifespan is too small for the comparison period.");
        ++disposals;
    }
    return disposals;
}
double EnvironmentalCalculator::calculatePenalty(int disposals, double penaltyPerDevice) {
    return disposals * penaltyPerDevice;
}
