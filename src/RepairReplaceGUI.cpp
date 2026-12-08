#include "RepairReplaceGUI.h"
#include "DecisionReport.h"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <stdexcept>
#include <cstdlib>
#include <clocale>
#include <regex>
#include <string>
namespace {
void margins(GtkWidget* w,int top,int right,int bottom,int left){gtk_widget_set_margin_top(w,top);gtk_widget_set_margin_end(w,right);gtk_widget_set_margin_bottom(w,bottom);gtk_widget_set_margin_start(w,left);}
const char* css=R"CSS(
window, #page, #center, #scroll-content, scrolledwindow, viewport { background-color: #ececec; color: #303030; }
* { font-family: Sans; font-size: 12px; }
#heading { font-size: 24px; font-weight: bold; }
#input-label, frame > label { font-weight: bold; }
frame > border { border: 1px solid #b8cce1; border-radius: 0; }
frame > label { padding: 0 4px; }
entry { min-height: 18px; padding: 0 2px; border: 1px solid #7e91a9; border-radius: 0; box-shadow: none; background: #fff; color: #303030; }
entry:focus { border-color: #527ca5; }
#compare { min-height: 29px; min-width: 165px; padding: 0 5px; border: 1px solid #8297ad; border-radius: 0; background-image: linear-gradient(to bottom,#e1edf7,#ffffff 28%,#b7cde1); color: #303030; font-size: 15px; font-weight: bold; }
#compare label { font-size: 15px; font-weight: bold; }
#compare:hover { background-image: linear-gradient(to bottom,#fff,#a8c7e2); }
#compare:active { background-image: none; background-color: #a8c7e2; }
#report, #report text { font-family: Monospace; font-size: 13px; background-color: #fff; color: #303030; }
scrollbar { background-color: #e9eef3; }
)CSS";
}
RepairReplaceGUI::RepairReplaceGUI():window_(gtk_window_new(GTK_WINDOW_TOPLEVEL)) {
    gtk_window_set_title(GTK_WINDOW(window_),"Repair vs Replace Decision Helper");
    gtk_window_set_default_size(GTK_WINDOW(window_),850,900);gtk_window_set_position(GTK_WINDOW(window_),GTK_WIN_POS_CENTER);
    g_signal_connect(window_,"destroy",G_CALLBACK(gtk_main_quit),nullptr);
    auto* style=gtk_css_provider_new();gtk_css_provider_load_from_data(style,css,-1,nullptr);gtk_style_context_add_provider_for_screen(gdk_screen_get_default(),GTK_STYLE_PROVIDER(style),GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);g_object_unref(style);
    auto* page=gtk_box_new(GTK_ORIENTATION_VERTICAL,12);gtk_widget_set_name(page,"page");gtk_container_add(GTK_CONTAINER(window_),page);
    auto* title=gtk_label_new("REPAIR vs REPLACE");gtk_widget_set_name(title,"heading");margins(title,16,8,8,8);gtk_box_pack_start(GTK_BOX(page),title,FALSE,FALSE,0);
    auto* mainScroll=gtk_scrolled_window_new(nullptr,nullptr);gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(mainScroll),GTK_POLICY_AUTOMATIC,GTK_POLICY_AUTOMATIC);gtk_scrolled_window_set_overlay_scrolling(GTK_SCROLLED_WINDOW(mainScroll),FALSE);gtk_box_pack_start(GTK_BOX(page),mainScroll,TRUE,TRUE,0);
    auto* center=gtk_box_new(GTK_ORIENTATION_VERTICAL,10);gtk_widget_set_name(center,"center");margins(center,0,12,12,12);gtk_widget_set_size_request(center,550,-1);auto* scrollContent=gtk_event_box_new();gtk_widget_set_name(scrollContent,"scroll-content");gtk_container_add(GTK_CONTAINER(scrollContent),center);gtk_container_add(GTK_CONTAINER(mainScroll),scrollContent);
    auto* frame=gtk_frame_new("Enter device information");gtk_box_pack_start(GTK_BOX(center),frame,FALSE,FALSE,0);
    auto* grid=gtk_grid_new();gtk_grid_set_row_spacing(GTK_GRID(grid),9);gtk_grid_set_column_spacing(GTK_GRID(grid),10);gtk_grid_set_column_homogeneous(GTK_GRID(grid),TRUE);gtk_container_set_border_width(GTK_CONTAINER(grid),3);gtk_container_add(GTK_CONTAINER(frame),grid);
    const char* labels[]={"Repair cost (Rs.)","Replacement cost (Rs.)","Repair lifespan (years)","Replacement lifespan (years)","Repair maintenance/year (Rs.)","Replacement maintenance/year (Rs.)","Repair warranty (years)","Replacement warranty (years)","Comparison period (years)","Disposal penalty (Rs.)"};
    const char* defaults[]={"2000","8000","2","5","1000","1500","1","3","4","500"};
    for(size_t i=0;i<fields_.size();++i){
        auto* label=gtk_label_new(labels[i]);gtk_widget_set_name(label,"input-label");gtk_label_set_xalign(GTK_LABEL(label),0);gtk_widget_set_hexpand(label,TRUE);
        fields_[i]=gtk_entry_new();gtk_entry_set_width_chars(GTK_ENTRY(fields_[i]),12);gtk_entry_set_text(GTK_ENTRY(fields_[i]),defaults[i]);gtk_widget_set_hexpand(fields_[i],TRUE);
        gtk_grid_attach(GTK_GRID(grid),label,0,static_cast<int>(i),1,1);gtk_grid_attach(GTK_GRID(grid),fields_[i],1,static_cast<int>(i),1,1);
    }
    button_=gtk_button_new_with_label("Compare Options");gtk_widget_set_name(button_,"compare");gtk_widget_set_halign(button_,GTK_ALIGN_CENTER);margins(button_,5,0,5,0);gtk_box_pack_start(GTK_BOX(center),button_,FALSE,FALSE,0);g_signal_connect(button_,"clicked",G_CALLBACK(onCompare),this);
    auto* reportFrame=gtk_frame_new("Decision report");gtk_box_pack_start(GTK_BOX(center),reportFrame,FALSE,FALSE,0);
    auto* reportScroll=gtk_scrolled_window_new(nullptr,nullptr);gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(reportScroll),GTK_POLICY_AUTOMATIC,GTK_POLICY_AUTOMATIC);gtk_scrolled_window_set_overlay_scrolling(GTK_SCROLLED_WINDOW(reportScroll),FALSE);gtk_widget_set_size_request(reportScroll,520,207);gtk_container_set_border_width(GTK_CONTAINER(reportScroll),2);gtk_container_add(GTK_CONTAINER(reportFrame),reportScroll);
    results_=gtk_text_view_new();gtk_widget_set_name(results_,"report");gtk_text_view_set_editable(GTK_TEXT_VIEW(results_),FALSE);gtk_text_view_set_cursor_visible(GTK_TEXT_VIEW(results_),FALSE);gtk_container_add(GTK_CONTAINER(reportScroll),results_);setReport("Enter the values and click Compare Options.");
    gtk_box_pack_start(GTK_BOX(center),chart_.widget(),FALSE,FALSE,0);
}
void RepairReplaceGUI::show(){gtk_widget_show_all(window_);}
void RepairReplaceGUI::compareDefaultsForTest(){gtk_button_clicked(GTK_BUTTON(button_));}
void RepairReplaceGUI::setReport(const std::string& s){
    auto* b=gtk_text_view_get_buffer(GTK_TEXT_VIEW(results_));gtk_text_buffer_set_text(b,s.c_str(),-1);
    GtkTextIter start;gtk_text_buffer_get_start_iter(b,&start);gtk_text_buffer_place_cursor(b,&start);gtk_text_view_scroll_to_mark(GTK_TEXT_VIEW(results_),gtk_text_buffer_get_insert(b),0,TRUE,0,0);
}
double RepairReplaceGUI::readValue(size_t i,const std::string& name)const{
    std::string s=gtk_entry_get_text(GTK_ENTRY(fields_[i]));
    auto space=[](unsigned char c){return std::isspace(c)!=0;};s.erase(s.begin(),std::find_if_not(s.begin(),s.end(),space));s.erase(std::find_if_not(s.rbegin(),s.rend(),space).base(),s.end());
    // Match Java's accepted numeric forms, including exponent and float suffixes.
    static const std::regex number(R"([+-]?(?:(?:[0-9]+(?:\.[0-9]*)?|\.[0-9]+)(?:[eE][+-]?[0-9]+)?|0[xX](?:[0-9a-fA-F]+(?:\.[0-9a-fA-F]*)?|\.[0-9a-fA-F]+)[pP][+-]?[0-9]+)[fFdD]?)");
    if(s=="NaN"||s=="+NaN"||s=="-NaN"||s=="Infinity"||s=="+Infinity"||s=="-Infinity")
        throw std::invalid_argument(name+" must be a finite, non-negative number.");
    if(!std::regex_match(s,number))throw std::invalid_argument("Enter a valid number for "+name+".");
    if(s.back()=='d'||s.back()=='D'||s.back()=='f'||s.back()=='F')s.pop_back();
    char* end=nullptr;
    double v=std::strtod(s.c_str(),&end);
    if(end!=s.c_str()+s.size())throw std::invalid_argument("Enter a valid number for "+name+".");
    if(!std::isfinite(v)||v<0)throw std::invalid_argument(name+" must be a finite, non-negative number.");
    return v;
}
void RepairReplaceGUI::onCompare(GtkWidget*,void* self){static_cast<RepairReplaceGUI*>(self)->compareOptions();}
void RepairReplaceGUI::compareOptions(){
    try{
        ComparisonInput i{};
        i.repairCost=readValue(0,"repair cost");i.replaceCost=readValue(1,"replacement cost");i.repairLife=readValue(2,"repair lifespan");i.replaceLife=readValue(3,"replacement lifespan");i.repairMaintenance=readValue(4,"repair maintenance");i.replaceMaintenance=readValue(5,"replacement maintenance");i.repairWarranty=readValue(6,"repair warranty");i.replaceWarranty=readValue(7,"replacement warranty");double h=readValue(8,"comparison period");i.penalty=readValue(9,"disposal penalty");
        if(i.repairLife<=0||i.replaceLife<=0||h<=0||h!=std::floor(h)||h>1000)throw std::invalid_argument("Lifespans must be positive and the comparison period must be a whole number between 1 and 1000.");
        i.horizon=static_cast<int>(h);auto r=compare(i);auto report=guiReport(i,r);chart_.setValues(r.repairFinancial,r.replaceFinancial,r.repairAdjusted,r.replaceAdjusted);setReport(report);
    }catch(const std::exception& e){auto* d=gtk_message_dialog_new(GTK_WINDOW(window_),GTK_DIALOG_MODAL,GTK_MESSAGE_ERROR,GTK_BUTTONS_OK,"%s",e.what());gtk_window_set_title(GTK_WINDOW(d),"Invalid Input");gtk_dialog_run(GTK_DIALOG(d));gtk_widget_destroy(d);}
}
int main(int argc,char** argv){
    bool test=argc>1&&std::string(argv[1])=="--compare-defaults";
    gtk_init(&argc,&argv);std::setlocale(LC_NUMERIC,"C");RepairReplaceGUI app;app.show();if(test)app.compareDefaultsForTest();gtk_main();return 0;
}
