#include "DecisionReport.h"
#include "CostCalculator.h"
#include "EnvironmentalCalculator.h"
#include <iostream>
#include <stdexcept>
void check(bool condition,const char* msg){if(!condition)throw std::runtime_error(msg);}
int main(){
    ComparisonInput i{2000,8000,2,5,1000,1500,1,3,4,500};auto r=compare(i);
    check(r.repairFinancial==6000&&r.replaceFinancial==9500,"default financial costs");
    check(r.repairDisposals==0&&r.replaceDisposals==1,"default disposals");
    check(r.repairAdjusted==6000&&r.replaceAdjusted==10000,"default adjusted costs");
    auto s=sensitivity(i,r);check(s[0].adjustedCost==6000&&s[1].adjustedCost==6000&&s[2].adjustedCost==8000,"default sensitivity");
    check(CostCalculator::calculateTotalCost(Device("test",100,2.5,20,1),6)==360,"partial cycle");
    check(CostCalculator::calculateTotalCost(Device("test",100,2,20,3),4)==200,"fully covered maintenance");
    check(EnvironmentalCalculator::estimateDisposals(true,2,4)==2,"boundary disposal count");
    check(EnvironmentalCalculator::estimateDisposals(true,2,5)==3,"subsequent disposals");
    check(EnvironmentalCalculator::estimateDisposals(false,0.5,5)==0,"repair disposal rule");
    check(recommendation(10,10,"TIE")=="TIE"&&recommendation(11,10,"TIE")=="REPLACE","recommendations");
    check(formatNumber(2.675,2)=="2.68"&&formatNumber(.005,2)=="0.01"&&formatNumber(.0001,2)=="0.00"&&formatNumber(999.995,2)=="1000.00","decimal rounding");
    bool guarded=false;try{CostCalculator::calculateTotalCost(Device("test",1,1e-20,0,0),1);}catch(const std::invalid_argument&){guarded=true;}check(guarded,"tiny lifespan guard");
    std::cout<<"All core checks passed.\n";
}
