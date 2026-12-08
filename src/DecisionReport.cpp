#include "DecisionReport.h"
#include "CostCalculator.h"
#include "EnvironmentalCalculator.h"
#include <charconv>
#include <cmath>
#include <sstream>
#include <stdexcept>
Device ComparisonInput::repair() const { return {"Repair",repairCost,repairLife,repairMaintenance,repairWarranty}; }
Device ComparisonInput::replacement() const { return {"Replace",replaceCost,replaceLife,replaceMaintenance,replaceWarranty}; }
DecisionResult compare(const ComparisonInput& i) {
    DecisionResult r{};
    r.repairFinancial = CostCalculator::calculateTotalCost(i.repair(), i.horizon);
    r.replaceFinancial = CostCalculator::calculateTotalCost(i.replacement(), i.horizon);
    r.repairDisposals = EnvironmentalCalculator::estimateDisposals(false,i.repairLife,i.horizon);
    r.replaceDisposals = EnvironmentalCalculator::estimateDisposals(true,i.replaceLife,i.horizon);
    r.repairAdjusted = r.repairFinancial + EnvironmentalCalculator::calculatePenalty(r.repairDisposals,i.penalty);
    r.replaceAdjusted = r.replaceFinancial + EnvironmentalCalculator::calculatePenalty(r.replaceDisposals,i.penalty);
    return r;
}
std::string recommendation(double a, double b, const std::string& tie) {
    if (a < b) return "REPAIR";
    if (b < a) return "REPLACE";
    return tie;
}
std::array<Scenario, 3> sensitivity(const ComparisonInput& i, const DecisionResult& r) {
    std::array<Scenario, 3> s{{{"OPTIMISTIC", i.repairLife*1.5,0,{}}, {"EXPECTED",i.repairLife,0,{}}, {"PESSIMISTIC",i.repairLife*0.5,0,{}}}};
    for (auto& x : s) {
        Device d("Repair",i.repairCost,x.lifespan,i.repairMaintenance,i.repairWarranty);
        x.adjustedCost = CostCalculator::calculateTotalCost(d,i.horizon) + EnvironmentalCalculator::calculatePenalty(EnvironmentalCalculator::estimateDisposals(false,x.lifespan,i.horizon),i.penalty);
        x.recommendation = recommendation(x.adjustedCost,r.replaceAdjusted,"TIE");
    }
    return s;
}
// Java Formatter rounds the decimal representation half-up; do not use binary
// printf rounding (e.g. 2.675 would otherwise print 2.67 instead of 2.68).
std::string formatNumber(double value, int decimals) {
    if (std::isnan(value)) return "NaN";
    if (std::isinf(value)) return value < 0 ? "-Infinity" : "Infinity";
    bool negative = std::signbit(value);
    char buf[128];
    auto cv = std::to_chars(buf,buf+sizeof buf,std::abs(value),std::chars_format::general);
    if (cv.ec != std::errc{}) throw std::runtime_error("Number formatting failed.");
    std::string digits(buf,cv.ptr);
    int exponent = 0;
    auto e = digits.find_first_of("eE");
    if(e != std::string::npos) { exponent=std::stoi(digits.substr(e+1)); digits.erase(e); }
    auto dot=digits.find('.');
    int point = dot==std::string::npos ? static_cast<int>(digits.size()) : static_cast<int>(dot);
    if(dot!=std::string::npos) digits.erase(dot,1);
    point+=exponent;
    int keep=point+decimals;
    if(keep<0) digits="0";
    else if(keep>=static_cast<int>(digits.size())) digits.append(keep-digits.size(),'0');
    else {
        bool up=digits[keep]>='5'; digits.resize(keep);
        if(up) { int j=static_cast<int>(digits.size())-1; while(j>=0 && digits[j]=='9') digits[j--]='0'; if(j>=0) ++digits[j]; else digits.insert(0,"1"); }
    }
    if(digits.size()<=static_cast<size_t>(decimals)) digits.insert(0,decimals+1-digits.size(),'0');
    auto first=digits.find_first_not_of('0');
    if(first!=std::string::npos && first<digits.size()-decimals-1) digits.erase(0,first);
    else if(digits.size()>static_cast<size_t>(decimals+1) && digits[0]=='0') digits.erase(0,digits.size()-decimals-1);
    if(decimals) digits.insert(digits.size()-decimals,".");
    return (negative?"-":"")+digits;
}
std::string guiReport(const ComparisonInput& i,const DecisionResult& r) {
    std::ostringstream out;
    auto f=[](double v){return formatNumber(v,2);};
    out << "COMPARISON PERIOD: " << i.horizon << " YEARS\n\n"
        << "REPAIR STRATEGY\nFinancial cost: Rs. " << f(r.repairFinancial) << "\nEstimated disposals: " << r.repairDisposals << "\nAdjusted cost: Rs. " << f(r.repairAdjusted)
        << "\n\nREPLACEMENT STRATEGY\nFinancial cost: Rs. " << f(r.replaceFinancial) << "\nEstimated disposals: " << r.replaceDisposals << "\nAdjusted cost: Rs. " << f(r.replaceAdjusted)
        << "\n\nRECOMMENDATION (INCLUDING PENALTY): " << recommendation(r.repairAdjusted,r.replaceAdjusted,"BOTH OPTIONS COST THE SAME")
        << "\n\nFINANCIAL-ONLY RESULT: " << recommendation(r.repairFinancial,r.replaceFinancial,"BOTH COST THE SAME")
        << "\n\nEnvironmental penalty is a user-defined assumption, not a measured impact.\nEstimates depend on the model assumptions."
        << "\n\n=== SENSITIVITY ANALYSIS ===\n";
    for(const auto& x:sensitivity(i,r)) out << x.name << ": repair lifespan = " << formatNumber(x.lifespan,1) << " years\nRepair adjusted cost = Rs. " << f(x.adjustedCost) << "\nRecommendation = " << x.recommendation << "\n\n";
    return out.str();
}
std::string cliReport(const DecisionResult& r) {
    auto f=[](double v){return formatNumber(v,2);};
    std::ostringstream out;
    out << "\n=== DECISION REPORT ===\nRepair financial cost: Rs. " << f(r.repairFinancial)
        << "\nReplacement financial cost: Rs. " << f(r.replaceFinancial)
        << "\nRepair disposal estimate: " << r.repairDisposals << "\nReplacement disposal estimate: " << r.replaceDisposals
        << "\nRepair adjusted cost: Rs. " << f(r.repairAdjusted) << "\nReplacement adjusted cost: Rs. " << f(r.replaceAdjusted)
        << "\nRecommendation: " << recommendation(r.repairAdjusted,r.replaceAdjusted,"COSTS ARE EQUAL")
        << "\n\nEnvironmental penalties are user-defined estimates.\n";
    return out.str();
}
