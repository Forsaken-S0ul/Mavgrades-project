#pragma once
#include <gtkmm.h>
#include <memory>
#include <string>
#include <vector>
#include "gradedata.hpp"

class MainWindow : public Gtk::Window
{
	public:
	MainWindow();
	~MainWindow() override;

	private:
	
	struct RankColumns : Gtk::TreeModel::ColumnRecord
	{
		Gtk::TreeModelColumn<int> rank;
		Gtk::TreeModelColumn<Glib::ustring> professor, gpa, students, sections;
		RankColumns() { add(rank); add(professor); add(gpa); add(students); add(sections); }
	};
	struct HistoryColumns : Gtk::TreeModel::ColumnRecord
	{
		Gtk::TreeModelColumn<Glib::ustring> term, gpa, change, students, courseGpa;
		HistoryColumns() { add(term); add(gpa); add(change); add(students); add(courseGpa); }
	};
	RankColumns rankColumns;
	HistoryColumns historyColumns;

	
	std::unique_ptr<GradeData> data;
	std::string lastSubject, lastNumber;       

	
	Gtk::Box root{Gtk::ORIENTATION_VERTICAL, 3};

	Gtk::Box fileBox{Gtk::ORIENTATION_HORIZONTAL, 7};
	Gtk::Button openButton{"Open MavGrades file"};
	Gtk::Label fileLabel{"No file loaded"};

	Gtk::Grid controls;
	Gtk::Label subjectLabel{"Subject (like CSE or math):"}, courseLabel{"Course number (1326 or somthing similar please):"},
	           fromLabel{"From year :"}, toLabel{"To year :"},
	           minLabel{"Minimum students:"};
	Gtk::Entry subjectEntry, courseEntry, fromEntry, toEntry;
	Gtk::SpinButton minStudentsSpin{Gtk::Adjustment::create(10, 1, 1000, 1), 1, 0};
	Gtk::Button harshButton{"Show 10 harshest graders"};
	Gtk::Button easyButton{"Show 10 easiest graders"};

	Gtk::Label rankingTitle{"Top 10 professors"};
	Gtk::TreeView rankingView;
	Gtk::ScrolledWindow rankingScroll;
	Glib::RefPtr<Gtk::ListStore> rankingStore;

	Gtk::Button historyButton{"Show selected professor over time"};
	Gtk::Label historyTitle{"Change over time"};
	Gtk::TreeView historyView;
	Gtk::ScrolledWindow historyScroll;
	Glib::RefPtr<Gtk::ListStore> historyStore;

	Gtk::Label status{"Choose a MavGrades JSON file to begin."};
	Gtk::Button exitButton{"Exit"};

	
	void openFile();
	void showRankings(bool harshest);
	void showHistory();
	void cleanUp();

	
	static std::string twoDecimals(double v);
	static std::string trimmed(const std::string& s);
	static bool readYear(const std::string& text, int blankValue, int& year);
};
