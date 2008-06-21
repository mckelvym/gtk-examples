#include <glade/glade-xml.h>
#include <glib.h>
#include <gtk/gtk.h>

#include <cstdarg>
#include <cstring>
#include <vector>
#include <fstream>
#include <gdkx.h>
#include <fcntl.h>
#include <inttypes.h>

#include <wait.h>
#include <regex.h>

using namespace std;

const gchar *progname = NULL;
GladeXML *xml;
bool leaving = false;

void flush_events ();
pid_t call_script (const gchar *, ...);
void create_tags ();
void update_progress_bar (gdouble);
void update_progress_bar ();

pid_t launch_child_pid;

void flush_events ()
{
	while (gtk_events_pending ())
		gtk_main_iteration ();
}

pid_t call_script (const gchar *order, ...)
{
	g_assert (order != NULL);

	// Get variable number of arguments
	std::vector<const gchar *> arg_list;
	va_list var_args;
	va_start (var_args, order);
	arg_list.push_back (order);
	do
		arg_list.push_back (va_arg (var_args, gchar *));
	while (arg_list[arg_list.size ()-1] != NULL);
	va_end (var_args);

	// Set script to use
	string script_name = "interface_worker.sh";

	// Build up exec params from var args
	const gchar * params[arg_list.size ()+3];
	params[0] = script_name.c_str ();
	params[1] = "arg2";
	params[2] = "arg3";
	for (unsigned i = 0; i < arg_list.size (); i++)
		params[i+3] = arg_list[i];
	params[arg_list.size ()+2] = NULL;

	// Fork-exec
	launch_child_pid = -1;
	if (script_name.compare ("") != 0)
	{
		if (!(launch_child_pid = fork ()))
		{
			execvp (params[0], const_cast<gchar **>(params));
			exit (0);
		}
	}

	return launch_child_pid;
}

void create_tags ()
{
}

void update_progress_bar (gdouble fraction)
{
}

void update_progress_bar ()
{
}

extern "C" gboolean on_main_window_delete_event (GtkWidget *widget,
						 GdkEvent *event,
						 gpointer user_data)
{
	leaving = true;
	gtk_main_quit ();
	return true;
}


int main (int argc, char **argv)
{
	progname = basename (argv[0]);

	g_thread_init (NULL);
	gdk_threads_init ();
	gtk_init (&argc, &argv);

	string glade_file = "interface.glade";
	xml = glade_xml_new (glade_file.c_str (), NULL, NULL);
	g_assert (xml != NULL);

	glade_xml_signal_autoconnect (xml);

	create_tags();//create tags for use in GtkTextBuffer
	int fd = ConnectionNumber (gdk_x11_get_default_xdisplay ());
	fcntl (fd, F_SETFD, FD_CLOEXEC);

	gdk_threads_enter ();
	gtk_main ();
	gdk_threads_leave ();
}
