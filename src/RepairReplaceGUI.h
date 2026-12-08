#pragma once
#include "CostChart.h"
#include <array>
#include <string>
class RepairReplaceGUI {
    GtkWidget* window_;
    std::array<GtkWidget*,10> fields_{};
    GtkWidget* results_;
    GtkWidget* button_;
    CostChart chart_;
    double readValue(size_t index,const std::string& name) const;
    void compareOptions();
    void setReport(const std::string& report);
    static void onCompare(GtkWidget*,void* self);
public:
    RepairReplaceGUI();
    void show();
    void compareDefaultsForTest();
};
