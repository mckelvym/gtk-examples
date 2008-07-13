#include <gtk/gtk.h>
#include <gdkx.h>
#include <fcntl.h>
#include "config.H"
#include "paramconf.H"
#include <iostream>
#include <csignal>
#include <cmath>

using namespace std;

config_t *conf;

void load_defaults (string param_file);
void signal_handler (int signal);
void print_usage ();

extern "C" gboolean on_window_main_delete_event (GtkWidget *widget,
						 GdkEvent *event,
						 gpointer user_data)
{
	conf->quit_app ();
	return true;
}

extern "C" gboolean on_window_main_map_event (GtkWidget *widget,
					      GdkEvent *event,
					      gpointer user_data)
{
	return false;
}

extern "C" gboolean on_button_quitapp_clicked (GtkWidget *widget,
					       gpointer user_data)
{
	conf->quit_app ();
	return false;
}

extern "C" gboolean on_button_buy_calculate_clicked (GtkWidget *widget,
						     gpointer user_data)
{
	float investment_amount = conf->get_entry_value ("entry_buy_investment_amount");
	float current_price = conf->get_entry_value ("entry_buy_current_price");
	float anticipated_price = conf->get_entry_value ("entry_buy_anticipated_price");
	float trading_fee = conf->get_entry_value ("entry_buy_trading_fee");
	float number_of_shares = 0.0;
	float gain_or_loss = 0.0;

	investment_amount -= trading_fee;
	number_of_shares = investment_amount / current_price;
	gain_or_loss = floor (number_of_shares) * anticipated_price - investment_amount;
	if (number_of_shares <= 0.000001 || current_price <= 0.000001)
	{
		conf->set_entry_value ("entry_buy_num_shares", "Error");
		conf->set_entry_value ("entry_buy_gain_loss", "Error");
	}
	else if (anticipated_price <= 0.000001)
	{
		conf->set_entry_value ("entry_buy_num_shares", number_of_shares);
		conf->set_entry_value ("entry_buy_gain_loss", "Error");
	}
	else
	{
		conf->set_entry_value ("entry_buy_num_shares", number_of_shares);
		conf->set_entry_value ("entry_buy_gain_loss", gain_or_loss);
	}

	return false;
}

extern "C" gboolean on_button_sell_calculate_clicked (GtkWidget *widget,
						      gpointer user_data)
{
	float investment_amount = conf->get_entry_value ("entry_sell_worth");
	float number_of_shares = conf->get_entry_value ("entry_sell_num_shares");
	float anticipated_price = conf->get_entry_value ("entry_sell_sell_price");
	float trading_fee = conf->get_entry_value ("entry_sell_trading_fee");
	float investment_price = 0.0;
	float gain_or_loss = 0.0;

	investment_price = investment_amount / number_of_shares;
	gain_or_loss = number_of_shares * anticipated_price - trading_fee - investment_amount;
	if (number_of_shares <= 0.000001)
	{
		conf->set_entry_value ("entry_sell_purchase_price", "Error");
		conf->set_entry_value ("entry_sell_gain_loss", "Error");
	}
	else
	{
		conf->set_entry_value ("entry_sell_purchase_price", investment_price);
		conf->set_entry_value ("entry_sell_gain_loss", gain_or_loss);
	}

	return false;
}

void load_defaults (string param_file)
{
	paramconf_t p;
	vector<string> params;
	string val;

	if (!p.read (param_file))
		return;

	params.push_back ("entry_sell_worth");
	params.push_back ("entry_sell_num_shares");
	params.push_back ("entry_sell_sell_price");
	params.push_back ("entry_sell_trading_fee");
	params.push_back ("entry_buy_investment_amount");
	params.push_back ("entry_buy_current_price");
	params.push_back ("entry_buy_anticipated_price");
	params.push_back ("entry_buy_trading_fee");

 	for (unsigned i = 0; i < params.size (); i++)
 	{
 		p.require (params[i].c_str (), val);
		conf->set_entry_value (params[i], val);
 	}
}

void signal_handler (int signal)
{
	printf ("%s: received signal %d, quitting.\n",
		conf->get_progname (), signal);
	exit (0);
}

void print_usage ()
{
	cout << "\nUsage: " << conf->get_progname () << " <options>\n"
	     << "\t[-d #x#]\t Window dimensions (WxH) [" << "].\n"
	     << "\n\n";
	exit (0);
}

int main (int argc, char **args)
{
	int opt;
	bool usage_error = false;
	conf = new config_t (basename (args[0]));
	signal (SIGINT, signal_handler);
	signal (SIGKILL, signal_handler);
	gtk_init (&argc, &args);

	while ((opt = getopt (argc, args, "d:?")) != -1 && !usage_error)
	{
		switch (opt)
		{
// 		case 'd':
// 			if (sscanf (optarg, "%ux%u", &width, &height) != 2)
// 				usage_error = true;
// 			usage_error = (!config->set_window_dimensions (width, height) || usage_error);
// 			break;
		case '?':
			usage_error = true;
			break;
		}
	}
	if (usage_error)
		print_usage ();

	conf->init ("interface.glade");
	g_assert (conf->set_script ("interface_worker.sh"));
	load_defaults ("stocktool.cfg");
	int fd = ConnectionNumber (gdk_x11_get_default_xdisplay ());
	fcntl (fd, F_SETFD, FD_CLOEXEC);

	gtk_main ();
}
