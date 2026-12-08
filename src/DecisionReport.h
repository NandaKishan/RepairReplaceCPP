#pragma once
#include "Device.h"
#include <array>
#include <string>
struct ComparisonInput {
    double repairCost, replaceCost, repairLife, replaceLife;
    double repairMaintenance, replaceMaintenance, repairWarranty, replaceWarranty;
    int horizon;
    double penalty;
    Device repair() const;
    Device replacement() const;
};
struct DecisionResult {
    double repairFinancial, replaceFinancial;
    int repairDisposals, replaceDisposals;
    double repairAdjusted, replaceAdjusted;
};
struct Scenario { std::string name; double lifespan, adjustedCost; std::string recommendation; };
DecisionResult compare(const ComparisonInput& input);
std::array<Scenario, 3> sensitivity(const ComparisonInput& input, const DecisionResult& result);
std::string recommendation(double repair, double replace, const std::string& tie);
std::string formatNumber(double value, int decimals);
std::string guiReport(const ComparisonInput& input, const DecisionResult& result);
std::string cliReport(const DecisionResult& result);
