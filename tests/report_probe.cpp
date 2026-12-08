#include "DecisionReport.h"
#include <iostream>
int main(){ComparisonInput i{};while(std::cin>>i.repairCost>>i.replaceCost>>i.repairLife>>i.replaceLife>>i.repairMaintenance>>i.replaceMaintenance>>i.repairWarranty>>i.replaceWarranty>>i.horizon>>i.penalty){std::cout<<guiReport(i,compare(i))<<"---END---\n";} }
