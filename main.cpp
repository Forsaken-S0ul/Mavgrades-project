#include <gtkmm.h>
#include "mainwindow.hpp"


// some of the code used in the project are directlyu from https://github.com/BudDavis/code/tree/main/cse1326
int main(int argc, char* argv[])
{
	Glib::RefPtr<Gtk::Application> app = Gtk::Application::create(argc, argv, "edu.uta.mavgrades.explorer");
	MainWindow window;
	return app->run(window);
}
