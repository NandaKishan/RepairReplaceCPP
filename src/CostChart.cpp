#include "CostChart.h"
#include "DecisionReport.h"
#include <algorithm>
#include <cmath>
#include <string>
namespace {
void color(cairo_t* c,int r,int g,int b){cairo_set_source_rgb(c,r/255.,g/255.,b/255.);}
void text(cairo_t* c,const std::string& s,double x,double y,bool center=false){
    if(center){cairo_text_extents_t e{};cairo_text_extents(c,s.c_str(),&e);x-=e.x_advance/2;}
    cairo_move_to(c,x,y);cairo_show_text(c,s.c_str());
}
void rounded(cairo_t* c,double x,double y,double w,double h){
    if(h<=0||w<=0)return;
    double r=std::min({4.,w/2,h/2}); constexpr double pi=3.141592653589793;
    cairo_new_sub_path(c);cairo_arc(c,x+w-r,y+r,r,-pi/2,0);cairo_arc(c,x+w-r,y+h-r,r,0,pi/2);cairo_arc(c,x+r,y+h-r,r,pi/2,pi);cairo_arc(c,x+r,y+r,r,pi,3*pi/2);cairo_close_path(c);cairo_fill(c);
}
}
CostChart::CostChart():widget_(gtk_drawing_area_new()){
    gtk_widget_set_size_request(widget_,520,260);gtk_widget_set_hexpand(widget_,TRUE);
    g_signal_connect(widget_,"draw",G_CALLBACK(draw),this);
}
void CostChart::setValues(double a,double b,double c,double d){values_={a,b,c,d};gtk_widget_queue_draw(widget_);}
gboolean CostChart::draw(GtkWidget* widget,cairo_t* c,void* data){
    auto& v=static_cast<CostChart*>(data)->values_;
    color(c,255,255,255);cairo_paint(c);
    color(c,64,64,64);cairo_select_font_face(c,"Sans",CAIRO_FONT_SLANT_NORMAL,CAIRO_FONT_WEIGHT_BOLD);cairo_set_font_size(c,15);
    text(c,"Estimated Cost Comparison",15,22);
    const char* labels[]={"Repair","Replace","Repair + penalty","Replace + penalty"};
    double maxValue=1;for(double value:v)maxValue=std::max(maxValue,value);
    int left=35,top=45,h=std::max(80,gtk_widget_get_allocated_height(widget)-100),w=std::max(100,gtk_widget_get_allocated_width(widget)-55);
    color(c,192,192,192);cairo_set_line_width(c,1);cairo_move_to(c,left,top+h+.5);cairo_line_to(c,left+w,top+h+.5);cairo_stroke(c);
    int slot=w/4,bar=std::min(48,slot-12);
    for(int i=0;i<4;i++){
        double ratio=v[i]/maxValue;int height=std::isfinite(ratio)?static_cast<int>(ratio*(h-25)):0;
        int x=left+i*slot+(slot-bar)/2,y=top+h-height;
        if(i%2==0)color(c,65,130,210);else color(c,235,155,65);
        rounded(c,x,y,bar,height);
        color(c,64,64,64);cairo_select_font_face(c,"Sans",CAIRO_FONT_SLANT_NORMAL,CAIRO_FONT_WEIGHT_NORMAL);cairo_set_font_size(c,10);
        text(c,formatNumber(v[i],0),x+bar/2.,std::max(top+12,y-5),true);
        text(c,labels[i],x+bar/2.,top+h+18,true);
    }
    return FALSE;
}
