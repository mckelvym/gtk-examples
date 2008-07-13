#include <gtk/gtk.h>
#include "config.H"

config_t::config_t (string progname)
{
	m_progname = progname;
	m_init = false;
	m_worker_script = "";
}

void config_t::init (string glade_file)
{
	g_assert (!m_init);
	m_xml = glade_xml_new (glade_file.c_str (), NULL, NULL);
	g_assert (m_xml);
	glade_xml_signal_autoconnect (m_xml);
}

const char *config_t::get_progname () const
{
	return m_progname.c_str ();
}

GladeXML *config_t::get_xml () const
{
	return m_xml;
}

void config_t::quit_app ()
{
	printf ("%s: quitting.\n",
		m_progname.c_str ());
	gtk_main_quit ();
}

void config_t::flush_events ()
{
	while (gtk_events_pending ())
		gtk_main_iteration ();
}

bool config_t::set_script (string script_name)
{
	FILE *fp;
	if (!(fp = fopen (script_name.c_str (), "r")))
		return false;
	fclose (fp);
	m_worker_script = script_name;
	return true;
}

pid_t config_t::call_script (const gchar *first_param, ...)
{
	g_assert (first_param);

	pid_t pid = -1;
	// Get variable number of arguments
	vector<const gchar *> arg_list;
	va_list var_args;
	va_start (var_args, first_param);
	arg_list.push_back (first_param);
	do
		arg_list.push_back (va_arg (var_args, gchar *));
	while (arg_list[arg_list.size ()-1]);
	va_end (var_args);

	// Build up exec params from var args
	const gchar * params[arg_list.size ()+1];
	params[0] = m_worker_script.c_str ();
	for (unsigned i = 0; i < arg_list.size (); i++)
		params[i+1] = arg_list[i];
	params[arg_list.size ()] = NULL;

	// Fork-exec
	if (m_worker_script.compare ("") != 0)
	{
		if (!(pid = fork ()))
		{
			execvp (params[0], const_cast<gchar **>(params));
			exit (0);
		}
	}

	return pid;
}

void config_t::create_text_tags ()
{
}

float config_t::get_entry_value (string widget_name)
{
	float return_val;
	string entry_val;

	entry_val = gtk_entry_get_text (GTK_ENTRY (glade_xml_get_widget (
							   m_xml,
							   widget_name.c_str ())));
	if (entry_val.compare ("") == 0)
	{
		gtk_entry_set_text (GTK_ENTRY (glade_xml_get_widget (
						       m_xml,
						       widget_name.c_str ())),
				    "0.0");
		return 0.000001;
	}

	sscanf (entry_val.c_str (), "%f", &return_val);
	return return_val;
}

void config_t::set_entry_value (string widget_name, float val)
{
	char temp_val[30];
	snprintf (temp_val, sizeof (temp_val) - 1, "%.2f", val);
	set_entry_value (widget_name, temp_val);
}

void config_t::set_entry_value (string widget_name, string val)
{
	gtk_entry_set_text (GTK_ENTRY (glade_xml_get_widget (
					       m_xml,
					       widget_name.c_str ())),
			    val.c_str ());
}
