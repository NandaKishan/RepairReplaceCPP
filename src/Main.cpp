#include "DecisionReport.h"
#include <cmath>
#include <iostream>
#include <exception>
int main() {
    ComparisonInput i{};
    std::cout << "=== Repair vs Replace Helper ===\n";
    auto read=[](const char* prompt,auto& value){std::cout<<prompt; return bool(std::cin>>value);};
    if (!read("Repair cost: ",i.repairCost) || !read("Replacement cost: ",i.replaceCost)
        || !read("Repair lifespan (years): ",i.repairLife) || !read("Replacement lifespan (years): ",i.replaceLife)
        || !read("Repair maintenance per year: ",i.repairMaintenance) || !read("Replacement maintenance per year: ",i.replaceMaintenance)
        || !read("Repair warranty (years): ",i.repairWarranty) || !read("Replacement warranty (years): ",i.replaceWarranty)
        || !read("Comparison period (years): ",i.horizon) || !read("Penalty per discarded device: ",i.penalty)) {
        std::cout<<"Invalid input.\n"; return 0;
    }
    for(double v:{i.repairCost,i.replaceCost,i.repairLife,i.replaceLife,i.repairMaintenance,i.replaceMaintenance,i.repairWarranty,i.replaceWarranty,i.penalty})
        if (!std::isfinite(v)||v<0) {std::cout<<"Invalid input.\n";return 0;}
    if(i.repairLife<=0||i.replaceLife<=0||i.horizon<=0) {std::cout<<"Invalid input.\n";return 0;}
    try {std::cout<<cliReport(compare(i));} catch(const std::exception& e){std::cout<<e.what()<<'\n';}
}
