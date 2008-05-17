#include <gtk/gtk.h>

int main (int argc, char **args)
{
	GtkWidget *window;

	// Init GTK+ and all supporting libraries
	gtk_init (&argc, &args);

	// Create new GTK window
	window = gtk_window_new (GTK_WINDOW_TOPLEVEL);
	gtk_window_set_title (GTK_WINDOW (window), "GTK+ Hello World");
	gtk_widget_show (window);

	// hand control over to main loop
	gtk_main ();
	return 0;
}
