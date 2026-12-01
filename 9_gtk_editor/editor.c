/* editor.c : GTK4 간단한 파일 편집기 (새 파일 / 열기 / 저장) */
#include <gtk/gtk.h>

GtkWidget *entry;     
GtkWidget *view;      
GtkWidget *status;   

static void set_status(const char *msg)
{
    gtk_label_set_text(GTK_LABEL(status), msg);
}

static void on_new(GtkWidget *w, gpointer data)
{
    GtkTextBuffer *buf = gtk_text_view_get_buffer(GTK_TEXT_VIEW(view));
    gtk_text_buffer_set_text(buf, "", -1);
    gtk_editable_set_text(GTK_EDITABLE(entry), "");
    set_status("새 파일");
}

static void on_open(GtkWidget *w, gpointer data)
{
    const char *name = gtk_editable_get_text(GTK_EDITABLE(entry));
    GtkTextBuffer *buf = gtk_text_view_get_buffer(GTK_TEXT_VIEW(view));
    char *text;
    char msg[512];
    GError *err = NULL;

    if (g_file_get_contents(name, &text, NULL, &err)) {
        gtk_text_buffer_set_text(buf, text, -1);
        g_free(text);
        g_snprintf(msg, sizeof(msg), "열기 완료: %s", name);
    } else {
        g_snprintf(msg, sizeof(msg), "열기 실패: %s", err->message);
        g_error_free(err);
    }
    set_status(msg);
}

static void on_save(GtkWidget *w, gpointer data)
{
    const char *name = gtk_editable_get_text(GTK_EDITABLE(entry));
    GtkTextBuffer *buf = gtk_text_view_get_buffer(GTK_TEXT_VIEW(view));
    GtkTextIter start, end;
    char *text;
    char msg[512];
    GError *err = NULL;

    if (name[0] == '\0') {
        set_status("파일 이름을 입력하세요");
        return;
    }
    gtk_text_buffer_get_bounds(buf, &start, &end);
    text = gtk_text_buffer_get_text(buf, &start, &end, FALSE);

    if (g_file_set_contents(name, text, -1, &err)) {
        g_snprintf(msg, sizeof(msg), "저장 완료: %s", name);
    } else {
        g_snprintf(msg, sizeof(msg), "저장 실패: %s", err->message);
        g_error_free(err);
    }
    g_free(text);
    set_status(msg);
}

static void activate(GtkApplication *app, gpointer data)
{
    GtkWidget *window, *vbox, *hbox, *scroll;
    GtkWidget *bnew, *bopen, *bsave;

    window = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(window), "간단한 편집기");
    gtk_window_set_default_size(GTK_WINDOW(window), 600, 400);

    vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    hbox = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);
    gtk_window_set_child(GTK_WINDOW(window), vbox);

    gtk_widget_set_margin_top(vbox, 8);
    gtk_widget_set_margin_bottom(vbox, 8);
    gtk_widget_set_margin_start(vbox, 8);
    gtk_widget_set_margin_end(vbox, 8);

    entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry), "파일 이름 (예: test.txt)");
    gtk_widget_set_hexpand(entry, TRUE);
    bnew = gtk_button_new_with_label("새 파일");
    bopen = gtk_button_new_with_label("열기");
    bsave = gtk_button_new_with_label("저장");
    gtk_box_append(GTK_BOX(hbox), entry);
    gtk_box_append(GTK_BOX(hbox), bnew);
    gtk_box_append(GTK_BOX(hbox), bopen);
    gtk_box_append(GTK_BOX(hbox), bsave);
    gtk_box_append(GTK_BOX(vbox), hbox);

    view = gtk_text_view_new();
    scroll = gtk_scrolled_window_new();
    gtk_scrolled_window_set_child(GTK_SCROLLED_WINDOW(scroll), view);
    gtk_widget_set_vexpand(scroll, TRUE);
    gtk_box_append(GTK_BOX(vbox), scroll);

    status = gtk_label_new("준비");
    gtk_label_set_xalign(GTK_LABEL(status), 0);
    gtk_box_append(GTK_BOX(vbox), status);

    g_signal_connect(bnew, "clicked", G_CALLBACK(on_new), NULL);
    g_signal_connect(bopen, "clicked", G_CALLBACK(on_open), NULL);
    g_signal_connect(bsave, "clicked", G_CALLBACK(on_save), NULL);

    gtk_window_present(GTK_WINDOW(window));
}

int main(int argc, char *argv[])
{
    GtkApplication *app;
    int status_code;

    app = gtk_application_new("org.lab3.editor", G_APPLICATION_DEFAULT_FLAGS);
    g_signal_connect(app, "activate", G_CALLBACK(activate), NULL);
    status_code = g_application_run(G_APPLICATION(app), argc, argv);
    g_object_unref(app);
    return status_code;
}
