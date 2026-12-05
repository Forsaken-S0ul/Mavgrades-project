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
         window.set_title("Student Grade Explorer");
         window.set_default_size(800,500);

         Gtk::Box root(Gtk::ORIENTATION_VERTICAL,10);
         Gtk::Label counterLabel("Counter: 0");
         Gtk::Button increaseButton("Increase");
         Gtk::Button decreaseButton("Decrease");

         root.pack_start(counterLabel, Gtk::PACK_SHRINK);
         root.pack_start(increaseButton, Gtk::PACK_SHRINK);
         root.pack_start(decreaseButton, Gtk::PACK_SHRINK);
         window.add(root);


         //run the application
        return app->run(window); //accesses the runmethod through pointer

};