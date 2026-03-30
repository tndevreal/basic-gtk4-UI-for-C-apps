#include <gtk/gtk.h>
//you HAVE to compile gcc with gtk4 args or it will not compile
//Use this to compile: "gcc FILENAME.c -o APPNAME $(pkg-config --cflags --libs gtk4)"

//created in archlinux

//create page w footer
GtkWidget* create_page(const char *footer_text) {
    GtkWidget *page = gtk_box_new(GTK_ORIENTATION_VERTICAL, 20);

    GtkWidget *content = gtk_box_new(GTK_ORIENTATION_VERTICAL, 20);
    gtk_widget_set_hexpand(content, TRUE);
    gtk_widget_set_vexpand(content, TRUE);

    GtkWidget *footer = gtk_label_new(footer_text);
    gtk_widget_add_css_class(footer, "footer");

    gtk_box_append(GTK_BOX(page), content);
    gtk_box_append(GTK_BOX(page), footer);

    return page;
}

//buttons
static void on_button1_clicked(GtkWidget *widget, gpointer data) {
    g_print("Button 1 pressed\n");
}

static void on_button2_clicked(GtkWidget *widget, gpointer data) {
    g_print("Button 2 pressed\n");
}

static void activate(GtkApplication *app, gpointer user_data) {
    GtkWidget *window = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(window), "APPNAME"); //put the application name here
    gtk_window_set_default_size(GTK_WINDOW(window), 900, 600);

    //CSS from ~/.config/DEFAULTUI-C/style.css
    //CHANGE THE PATH IF YOU ARE MAKING A PROGRAM ON THIS UI
    //style.css is not auto-generated so make sure to include it in your program's installer
    const char *home = g_get_home_dir();
    char css_path[512];
    snprintf(css_path, sizeof(css_path), "%s/.config/DEFAULTUI-C/style.css", home);

    GtkCssProvider *css = gtk_css_provider_new();
    gtk_css_provider_load_from_path(css, css_path);
    gtk_style_context_add_provider_for_display(
        gdk_display_get_default(),
        GTK_STYLE_PROVIDER(css),
        GTK_STYLE_PROVIDER_PRIORITY_USER
    );

    GtkWidget *main_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0);

    GtkWidget *stack = gtk_stack_new();
    gtk_stack_set_transition_type(GTK_STACK(stack), GTK_STACK_TRANSITION_TYPE_SLIDE_LEFT_RIGHT);
    gtk_stack_set_transition_duration(GTK_STACK(stack), 300);

    //page 1
    GtkWidget *page1 = create_page("Footer: Dashboard");
    GtkWidget *btn1 = gtk_button_new_with_label("Run button1()");
    gtk_box_append(GTK_BOX(gtk_widget_get_first_child(page1)), btn1);
    g_signal_connect(btn1, "clicked", G_CALLBACK(on_button1_clicked), NULL);
    gtk_stack_add_titled(GTK_STACK(stack), page1, "page1", "Dashboard");

    //page 2
    GtkWidget *page2 = create_page("Footer: Settings");
    GtkWidget *btn2 = gtk_button_new_with_label("Run button2()");
    gtk_box_append(GTK_BOX(gtk_widget_get_first_child(page2)), btn2);
    g_signal_connect(btn2, "clicked", G_CALLBACK(on_button2_clicked), NULL);
    gtk_stack_add_titled(GTK_STACK(stack), page2, "page2", "Settings");

    //page 3
    GtkWidget *page3 = create_page("Footer: System Info");
    GtkWidget *label3 = gtk_label_new("System information goes here...");
    gtk_box_append(GTK_BOX(gtk_widget_get_first_child(page3)), label3);
    gtk_stack_add_titled(GTK_STACK(stack), page3, "page3", "System");

    //page 4
    GtkWidget *page4 = create_page("Footer: Logs");
    GtkWidget *label4 = gtk_label_new("Log output will appear here...");
    gtk_box_append(GTK_BOX(gtk_widget_get_first_child(page4)), label4);
    gtk_stack_add_titled(GTK_STACK(stack), page4, "page4", "Logs");

    //sidebar
    GtkWidget *sidebar = gtk_stack_sidebar_new();
    gtk_stack_sidebar_set_stack(GTK_STACK_SIDEBAR(sidebar), GTK_STACK(stack));

    gtk_box_append(GTK_BOX(main_box), sidebar);
    gtk_box_append(GTK_BOX(main_box), stack);

    gtk_window_set_child(GTK_WINDOW(window), main_box);
    gtk_window_present(GTK_WINDOW(window));
}

int main(int argc, char **argv) {
    GtkApplication *app = gtk_application_new("APPNAME", G_APPLICATION_DEFAULT_FLAGS); //application name on "APPNAME" again 
    g_signal_connect(app, "activate", G_CALLBACK(activate), NULL);
    int status = g_application_run(G_APPLICATION(app), argc, argv);
    g_object_unref(app);
    return status;
}
