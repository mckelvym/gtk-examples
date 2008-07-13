#ifndef CONFIG_H
#define CONFIG_H

#include <cstdarg>
#include <string>
#include <vector>
#include <glade/glade-xml.h>

using namespace std;

class config_t
{
public:
	config_t (string progname);
	void init (string glade_file);

	const char *get_progname () const;
	GladeXML *get_xml () const;
	void quit_app ();

	bool set_script (string script_name);
	pid_t call_script (const gchar *first_param, ...);

	void flush_events ();
	void create_text_tags ();

	float get_entry_value (string widget_name);
	void set_entry_value (string widget_name, float val);
	void set_entry_value (string widget_name, string val);
private:
	bool m_init;
	string m_progname;
	string m_worker_script;
	GladeXML *m_xml;
};

#endif
