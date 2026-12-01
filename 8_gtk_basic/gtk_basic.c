/* gtk_basic.c : GTK4 기본 위젯 (윈도우, 박스, 레이블, 엔트리, 버튼, 시그널) */
#include <gtk/gtk.h>

GtkWidget *label;
GtkWidget *entry;
int clicks = 0;

static void on_hello(GtkWidget *w, gpointer data)
{
    const char *name = gtk_editable_get_text(GTK_EDITABLE(entry));
    char buf[256];

    clicks++;
    g_snprintf(buf, sizeof(buf), "안녕하세요, %s님! (클릭 %d번)", name, clicks);
    gtk_label_set_text(GTK_LABEL(label), buf);
}

static void on_quit(GtkWidget *w, gpointer win)
{
    gtk_window_destroy(GTK_WINDOW(win));
}

static void activate(GtkApplication *app, gpointer data)
{
    GtkWidget *window, *box, *btn1, *btn2;

    window = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(window), "GTK 기본 위젯");
    gtk_window_set_default_size(GTK_WINDOW(window), 300, 150);

    box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_window_set_child(GTK_WINDOW(window), box);

    label = gtk_label_new("이름을 입력하세요");
    entry = gtk_entry_new();
    btn1 = gtk_button_new_with_label("인사하기");
    btn2 = gtk_button_new_with_label("종료");

    gtk_box_append(GTK_BOX(box), label);
    gtk_box_append(GTK_BOX(box), entry);
    gtk_box_append(GTK_BOX(box), btn1);
    gtk_box_append(GTK_BOX(box), btn2);

    g_signal_connect(btn1, "clicked", G_CALLBACK(on_hello), NULL);
    g_signal_connect(entry, "activate", G_CALLBACK(on_hello), NULL);
    g_signal_connect(btn2, "clicked", G_CALLBACK(on_quit), window);

    gtk_window_present(GTK_WINDOW(window));
}

int main(int argc, char *argv[])
{
    GtkApplication *app;
    int status;

    app = gtk_application_new("org.lab3.basic", G_APPLICATION_DEFAULT_FLAGS);
    g_signal_connect(app, "activate", G_CALLBACK(activate), NULL);
    status = g_application_run(G_APPLICATION(app), argc, argv);
    g_object_unref(app);
    return status;
}
