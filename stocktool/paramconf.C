#include "paramconf.H"

#include <fstream>
#include <iostream>

using namespace std;

paramconf_t::paramconf_t ()
{
}

bool paramconf_t::read (string const &filename)
{
	ifstream in (filename.c_str ());
	if (!in)
		return false;

	m_filename = filename;
	m_values.clear ();

	string line;
	while (getline (in, line))
	{
		line = trim (line);
		if (line.empty () || line[0] == '#' || line[0] == ';')
			continue;

		// The name ends at the first space, tab or '='.
		string::size_type end = line.find_first_of (" \t=");
		if (end == string::npos)
			continue;

		string name = line.substr (0, end);
		string value = trim (line.substr (end));
		if (!value.empty () && value[0] == '=')
			value = trim (value.substr (1));

		value = unquote (value);
		if (!value.empty ())
			m_values[name] = value;
	}
	return true;
}

bool paramconf_t::get (string const &name, string &value) const
{
	map<string, string>::const_iterator it = m_values.find (name);
	if (it == m_values.end ())
		return false;
	value = it->second;
	return true;
}

bool paramconf_t::require (string const &name, string &value) const
{
	if (get (name, value))
		return true;
	cerr << m_filename << ": no value for '" << name << "'\n";
	return false;
}

string paramconf_t::trim (string const &text)
{
	string::size_type first = text.find_first_not_of (" \t\r\n");
	if (first == string::npos)
		return "";
	string::size_type last = text.find_last_not_of (" \t\r\n");
	return text.substr (first, last - first + 1);
}

string paramconf_t::unquote (string const &text)
{
	if (text.size () >= 2
	    && (text[0] == '\'' || text[0] == '"')
	    && text[text.size () - 1] == text[0])
		return text.substr (1, text.size () - 2);
	return text;
}
