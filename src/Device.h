#pragma once
#include <string>
class Device {
    std::string name;
    double initialCost, lifespan, annualMaintenance, warrantyYears;
public:
    Device(std::string name, double initialCost, double lifespan,
           double annualMaintenance, double warrantyYears);
    const std::string& getName() const;
    double getInitialCost() const;
    double getLifespan() const;
    double getAnnualMaintenance() const;
    double getWarrantyYears() const;
};
