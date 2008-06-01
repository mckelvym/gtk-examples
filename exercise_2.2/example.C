#include <gtk/gtk.h>
#include <libgen.h>
#include <string>

using namespace std;

gchar const *progname;
guint window_size_x = 200;
guint window_size_y = 200;
GtkWidget *window;
GtkWidget *label;

static void gtk_destroy_widget (GtkWidget*, gpointer);
static gboolean gtk_delete_event (GtkWidget*, GdkEvent*, gpointer);
static gboolean gtk_keypress_event (GtkWidget*, GdkEvent*, gpointer);
static void property_changed (GObject*, GParamSpec*, gpointer);

int main (int argc, char **args)
{
	progname = basename (args[0]);

	// Init GTK+ and all supporting libraries
// 	gtk_init (&argc, &args);
	gboolean init_ok = gtk_init_check (&argc, &args);
	if (!init_ok)
	{
		fprintf (stderr,
			 "%s: Error: couldn't init GTK+, please check your \
configuration and try again.",
			 progname);
		return 1;
	}

	// Create new GTK window
	window = gtk_window_new (GTK_WINDOW_TOPLEVEL);
	// as opposed to GTK_WINDOW_POPUP
	gtk_window_set_decorated (GTK_WINDOW (window), true);
	gtk_window_set_title (GTK_WINDOW (window), "GTK+ Hello World");
	gtk_container_set_border_width (GTK_CONTAINER (window), 10);
//	gtk_widget_set_size_request (window, window_size_x, window_size_y);
	g_object_set (window, "default-width", window_size_x, NULL);
	g_object_set (window, "default-height", window_size_y, NULL);

	g_signal_connect (G_OBJECT (window), "destroy",
			  G_CALLBACK (gtk_destroy_widget), NULL);
	g_signal_connect (G_OBJECT (window), "delete_event",
			  G_CALLBACK (gtk_delete_event), NULL);
	g_signal_connect (G_OBJECT (window), "key-press-event",
			  G_CALLBACK (gtk_keypress_event), NULL);
	g_signal_connect (G_OBJECT (window), "notify::title",
			  G_CALLBACK (property_changed), NULL);

	label = gtk_label_new ("Press any key to swap text.");
//	gtk_label_set_text (GTK_LABEL (label), "Hello World!");
//	gtk_label_set_markup (GTK_LABEL (label), "<b>Hello World!!</b>");
//	gtk_label_set_selectable (GTK_LABEL (label), true);

	printf ("%s: Label text is: '%s'\n",
		progname,
		gtk_label_get_text (GTK_LABEL (label)));

	gtk_container_add (GTK_CONTAINER (window), label);
//	gtk_widget_show (window);
	gtk_widget_show_all (window);

	// hand control over to main loop
	gtk_main ();
	return 0;
}

static void gtk_destroy_widget (GtkWidget *widget_, gpointer data_)
{
	gtk_main_quit ();
}

static gboolean gtk_delete_event (GtkWidget *widget_, GdkEvent *event_,
				  gpointer data_)
{
	if (event_->type == GDK_DELETE)
	{
		printf ("%s: event type is GDK_DELETE.\n",
			progname);
		return false;
	}
	else
	{
		printf ("%s: unknown event type.\n",
			progname);
		return true;
	}
}

static gboolean gtk_keypress_event (GtkWidget *widget_, GdkEvent *event_,
				    gpointer data_)
{
	if (event_->type == GDK_KEY_PRESS)
	{
		string quit = "q";
		if (quit.compare (((GdkEventKey*) event_)->string) == 0)
			gtk_main_quit ();

		printf ("\n%s: event type is GDK_KEY_PRESS.\n",
			progname);
		printf ("%s: old\n\twindow_title=%s\n\tlabel=%s\n",
			progname,
			gtk_window_get_title (GTK_WINDOW (window)),
			gtk_label_get_text (GTK_LABEL (label)));

		gchar* string1;
		gchar* string2;
		g_object_get (window, "title", &string1, NULL);
		g_object_get (label, "label", &string2, NULL);

		printf ("%s: intermediate values\
\n\twindow_title=%s\n\tlabel=%s\n",
			progname,
			string1,
			string2);

		g_object_set (window, "title", string2, NULL);
		g_object_set (label, "label", string1, NULL);

		printf ("%s: new\n\twindow_title=%s\n\tlabel=%s\n",
			progname,
			gtk_window_get_title (GTK_WINDOW (window)),
			gtk_label_get_text (GTK_LABEL (label)));
		return false;
	}
	else
	{
		printf ("%s: unknown event type.\n",
			progname);
		return true;
	}
}

static void property_changed (GObject* obj_, GParamSpec* property_,
			      gpointer data_)
{
	printf ("%s: property_changed callback (%s->%s).\n",
		progname,
		g_type_name (property_->owner_type),
		property_->name);
}
