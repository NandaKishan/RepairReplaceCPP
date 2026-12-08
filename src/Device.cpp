#include "Device.h"
#include <utility>
Device::Device(std::string n, double c, double l, double m, double w)
    : name(std::move(n)), initialCost(c), lifespan(l), annualMaintenance(m), warrantyYears(w) {}
const std::string& Device::getName() const { return name; }
double Device::getInitialCost() const { return initialCost; }
double Device::getLifespan() const { return lifespan; }
double Device::getAnnualMaintenance() const { return annualMaintenance; }
double Device::getWarrantyYears() const { return warrantyYears; }
