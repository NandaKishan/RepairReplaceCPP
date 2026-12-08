#pragma once
class EnvironmentalCalculator {
public:
    static int estimateDisposals(bool replacing, double lifespan, int horizon);
    static double calculatePenalty(int disposals, double penaltyPerDevice);
};
