#pragma once
#include "GtkCompat.h"
#include <array>
class CostChart {
    GtkWidget* widget_;
    std::array<double,4> values_{};
    static gboolean draw(GtkWidget* widget,cairo_t* cr,void* data);
public:
    CostChart();
    GtkWidget* widget() const {return widget_;}
    void setValues(double repairFinancial,double replaceFinancial,double repairAdjusted,double replaceAdjusted);
};
