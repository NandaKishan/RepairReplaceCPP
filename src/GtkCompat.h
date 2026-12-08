#pragma once
// Normal builds use the official GTK3 headers. The optional runtime-only Linux
// build uses this small declaration subset when only the shared libraries exist.
#ifdef RR_GTK_RUNTIME_ONLY
extern "C" {
struct GtkWidget; struct GtkTextBuffer; struct GtkTextMark; struct GtkCssProvider; struct GdkScreen; struct GError; struct cairo_t;
typedef int gboolean; typedef void (*GCallback)();
struct cairo_text_extents_t { double x_bearing,y_bearing,width,height,x_advance,y_advance; };
void gtk_init(int*,char***); void gtk_main(); void gtk_main_quit();
GtkWidget* gtk_window_new(int); void gtk_window_set_title(GtkWidget*,const char*); void gtk_window_set_default_size(GtkWidget*,int,int); void gtk_window_set_position(GtkWidget*,int);
GtkWidget* gtk_event_box_new(); GtkWidget* gtk_box_new(int,int); void gtk_box_pack_start(GtkWidget*,GtkWidget*,gboolean,gboolean,unsigned);
GtkWidget* gtk_label_new(const char*); void gtk_label_set_xalign(GtkWidget*,float);
GtkWidget* gtk_frame_new(const char*); GtkWidget* gtk_grid_new(); void gtk_grid_set_row_spacing(GtkWidget*,unsigned); void gtk_grid_set_column_spacing(GtkWidget*,unsigned); void gtk_grid_set_column_homogeneous(GtkWidget*,gboolean); void gtk_grid_attach(GtkWidget*,GtkWidget*,int,int,int,int);
GtkWidget* gtk_entry_new(); void gtk_entry_set_text(GtkWidget*,const char*); const char* gtk_entry_get_text(GtkWidget*); void gtk_entry_set_width_chars(GtkWidget*,int);
GtkWidget* gtk_button_new_with_label(const char*); void gtk_button_clicked(GtkWidget*);
GtkWidget* gtk_scrolled_window_new(void*,void*); void gtk_scrolled_window_set_policy(GtkWidget*,int,int); void gtk_scrolled_window_set_overlay_scrolling(GtkWidget*,gboolean);
GtkWidget* gtk_text_view_new(); void gtk_text_view_set_editable(GtkWidget*,gboolean); void gtk_text_view_set_cursor_visible(GtkWidget*,gboolean); GtkTextBuffer* gtk_text_view_get_buffer(GtkWidget*); void gtk_text_buffer_set_text(GtkTextBuffer*,const char*,int); GtkTextMark* gtk_text_buffer_get_insert(GtkTextBuffer*); void gtk_text_view_scroll_to_mark(GtkWidget*,GtkTextMark*,double,gboolean,double,double);
// GtkTextIter is an opaque-by-contract value with the public GTK3 ABI layout.
struct GtkTextIter { void* dummy1; void* dummy2; int dummy3,dummy4,dummy5,dummy6,dummy7,dummy8; void* dummy9; void* dummy10; int dummy11,dummy12,dummy13; void* dummy14; };
void gtk_text_buffer_get_start_iter(GtkTextBuffer*,GtkTextIter*); void gtk_text_buffer_place_cursor(GtkTextBuffer*,const GtkTextIter*);
GtkWidget* gtk_drawing_area_new(); void gtk_widget_queue_draw(GtkWidget*); int gtk_widget_get_allocated_width(GtkWidget*); int gtk_widget_get_allocated_height(GtkWidget*);
void gtk_widget_set_name(GtkWidget*,const char*); void gtk_widget_set_size_request(GtkWidget*,int,int); void gtk_widget_set_hexpand(GtkWidget*,gboolean); void gtk_widget_set_halign(GtkWidget*,int); void gtk_widget_set_margin_top(GtkWidget*,int); void gtk_widget_set_margin_bottom(GtkWidget*,int); void gtk_widget_set_margin_start(GtkWidget*,int); void gtk_widget_set_margin_end(GtkWidget*,int); void gtk_widget_show_all(GtkWidget*); void gtk_widget_destroy(GtkWidget*);
void gtk_container_add(GtkWidget*,GtkWidget*); void gtk_container_set_border_width(GtkWidget*,unsigned);
GtkCssProvider* gtk_css_provider_new(); gboolean gtk_css_provider_load_from_data(GtkCssProvider*,const char*,long,GError**); GdkScreen* gdk_screen_get_default(); void gtk_style_context_add_provider_for_screen(GdkScreen*,void*,unsigned);
GtkWidget* gtk_message_dialog_new(GtkWidget*,int,int,int,const char*,...); int gtk_dialog_run(GtkWidget*);
unsigned long g_signal_connect_data(void*,const char*,GCallback,void*,void*,int); void g_object_unref(void*);
void cairo_set_source_rgb(cairo_t*,double,double,double); void cairo_paint(cairo_t*); void cairo_select_font_face(cairo_t*,const char*,int,int); void cairo_set_font_size(cairo_t*,double); void cairo_move_to(cairo_t*,double,double); void cairo_show_text(cairo_t*,const char*); void cairo_text_extents(cairo_t*,const char*,cairo_text_extents_t*); void cairo_line_to(cairo_t*,double,double); void cairo_set_line_width(cairo_t*,double); void cairo_stroke(cairo_t*); void cairo_new_sub_path(cairo_t*); void cairo_arc(cairo_t*,double,double,double,double,double); void cairo_close_path(cairo_t*); void cairo_fill(cairo_t*); void cairo_rectangle(cairo_t*,double,double,double,double);
}
#define GTK_WINDOW(x) (x)
#define GTK_BOX(x) (x)
#define GTK_LABEL(x) (x)
#define GTK_FRAME(x) (x)
#define GTK_GRID(x) (x)
#define GTK_ENTRY(x) (x)
#define GTK_BUTTON(x) (x)
#define GTK_SCROLLED_WINDOW(x) (x)
#define GTK_TEXT_VIEW(x) (x)
#define GTK_CONTAINER(x) (x)
#define GTK_DIALOG(x) (x)
#define GTK_STYLE_PROVIDER(x) (x)
#define G_CALLBACK(x) reinterpret_cast<GCallback>(x)
#define g_signal_connect(a,b,c,d) g_signal_connect_data(a,b,c,d,nullptr,0)
#define GTK_WINDOW_TOPLEVEL 0
#define GTK_WIN_POS_CENTER 1
#define GTK_ORIENTATION_VERTICAL 1
#define GTK_POLICY_AUTOMATIC 1
#define GTK_ALIGN_CENTER 3
#define GTK_DIALOG_MODAL 1
#define GTK_MESSAGE_ERROR 3
#define GTK_BUTTONS_OK 1
#define GTK_STYLE_PROVIDER_PRIORITY_APPLICATION 600
#define CAIRO_FONT_SLANT_NORMAL 0
#define CAIRO_FONT_WEIGHT_NORMAL 0
#define CAIRO_FONT_WEIGHT_BOLD 1
#define TRUE 1
#define FALSE 0
#else
#include <gtk/gtk.h>
#include <cairo.h>
#endif
