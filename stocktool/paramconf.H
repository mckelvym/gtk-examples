#ifndef PARAMCONF_H
#define PARAMCONF_H

#include <map>
#include <string>

// Reads a text file of "name = value" lines into a table.
// Blank lines and lines that start with '#' or ';' are ignored.
// A value can be in single or double quotes.
class paramconf_t
{
public:
	paramconf_t ();

	bool read (std::string const &filename);

	bool get (std::string const &name, std::string &value) const;
	bool require (std::string const &name, std::string &value) const;

private:
	static std::string trim (std::string const &text);
	static std::string unquote (std::string const &text);

	std::string m_filename;
	std::map<std::string, std::string> m_values;
};

#endif
