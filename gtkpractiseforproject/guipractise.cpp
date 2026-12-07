#include <iostream>
#include <string>
#include <gtkmm.h>

int main (int argc, char *argv[])
{
    // this is creating an application 
    Glib::RefPtr<Gtk::Application> app = Gtk::Application::create(
        argc, argv, "edu.mavgrades");
         //create() is method in gtk that creates application object


         Gtk::Window window;  //create a window (the actual display)
         //set window properties that are by deafult available in gtk
         window.set_title("Student Search");
         window.set_default_size(800,500);
  
  Gtk::Grid grid;
         grid.set_row_spacing(10);
         grid.set_column_spacing(10);

         Gtk::Label nameLabel("Student Name: ");
         Gtk::Entry nameEntry;
         Gtk::Label idLabel("Student ID:");
         Gtk::Entry idEntry;
         Gtk::Button searchButton("search");

         grid.attach(nameLabel, 0, 0, 1, 1);
         grid.attach(nameEntry, 1, 0, 1, 1);

         grid.attach(idLabel, 0 , 1, 1, 1);
         grid.attach(idEntry, 1, 1, 1, 1);

         grid.attach(searchButton, 1, 2, 1, 1);

         window.add(grid);

         window.show_all();
         return app->run(window);
         
        //syntax:- grid.attach(row,column,column span, row span);

}