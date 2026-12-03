#include "mainwindow.hpp"

#include <algorithm>
#include <cctype>
#include <iomanip>
#include <sstream>

std::string MainWindow::twoDecimals(double v)
{
	std::ostringstream out;
	out << std::fixed << std::setprecision(2) << v;
	return out.str();
}

// Removes spaces at the start and end of what the user typed.
std::string MainWindow::trimmed(const std::string& s)
{
	std::size_t first = s.find_first_not_of(" \t\r\n");
	if (first == std::string::npos) return "";
	std::size_t last = s.find_last_not_of(" \t\r\n");
	return s.substr(first, last - first + 1);
}

// Turns the text of a year box into a number.
// A blank box is allowed and gives blankValue. Returns false if the text is not a year.
bool MainWindow::readYear(const std::string& text, int blankValue, int& year)
{
	std::string t = trimmed(text);
	if (t.empty()) { year = blankValue; return true; }
	if (t.size() != 4) return false;
	for (char c : t)
		if (!std::isdigit(static_cast<unsigned char>(c))) return false;
	year = std::stoi(t);
	return true;
}

MainWindow::MainWindow()
{
	set_title("MavGrades Explorer - professor grading");
	set_default_size(400, 860);
	set_border_width(16);
	add(root);

	fileBox.pack_start(openButton, Gtk::PACK_SHRINK);
	fileBox.pack_start(fileLabel, Gtk::PACK_EXPAND_WIDGET);
	fileLabel.set_xalign(0.0f);
	root.pack_start(fileBox, Gtk::PACK_SHRINK);


	controls.set_column_spacing(8);
	controls.set_row_spacing(6);
	controls.attach(subjectLabel,    0, 0, 1, 1);
	controls.attach(subjectEntry,    1, 0, 1, 1);
	controls.attach(courseLabel,     2, 0, 1, 1);
	controls.attach(courseEntry,     3, 0, 1, 1);
	controls.attach(fromLabel,       0, 1, 1, 1);
	controls.attach(fromEntry,       1, 1, 1, 1);
	controls.attach(toLabel,         2, 1, 1, 1);
	controls.attach(toEntry,         3, 1, 1, 1);
	controls.attach(minLabel,        0, 2, 1, 1);
	controls.attach(minStudentsSpin, 1, 2, 1, 1);
	controls.attach(harshButton,     2, 2, 1, 1);
	controls.attach(easyButton,      3, 2, 1, 1);
	subjectEntry.set_width_chars(12);
	courseEntry.set_width_chars(12);
	fromEntry.set_width_chars(12);
	toEntry.set_width_chars(12);
	fromEntry.set_placeholder_text("blank = earliest");
	toEntry.set_placeholder_text("blank = latest");
	root.pack_start(controls, Gtk::PACK_SHRINK);


	rankingStore = Gtk::ListStore::create(rankColumns);
	rankingView.set_model(rankingStore);
	rankingView.append_column("#", rankColumns.rank);
	rankingView.append_column("Professor", rankColumns.professor);
	rankingView.append_column("Average GPA", rankColumns.gpa);
	rankingView.append_column("Students graded", rankColumns.students);
	rankingView.append_column("Sections", rankColumns.sections);
	rankingView.get_column(1)->set_expand(true);
	rankingScroll.add(rankingView);
	rankingScroll.set_policy(Gtk::POLICY_AUTOMATIC, Gtk::POLICY_AUTOMATIC);
	rankingScroll.set_min_content_height(250);
	rankingScroll.set_vexpand(true);
	rankingTitle.set_xalign(0.0f);
	root.pack_start(rankingTitle, Gtk::PACK_SHRINK);
	root.pack_start(rankingScroll, Gtk::PACK_EXPAND_WIDGET);

	
	historyStore = Gtk::ListStore::create(historyColumns);
	historyView.set_model(historyStore);
	historyView.append_column("Term", historyColumns.term);
	historyView.append_column("Professor GPA", historyColumns.gpa);
	historyView.append_column("Change vs. previous term", historyColumns.change);
	historyView.append_column("Students graded", historyColumns.students);
	historyView.append_column("All professors' GPA (same course, same term)", historyColumns.courseGpa);
	historyScroll.add(historyView);
	historyScroll.set_policy(Gtk::POLICY_AUTOMATIC, Gtk::POLICY_AUTOMATIC);
	historyScroll.set_min_content_height(200);
	historyScroll.set_vexpand(true);
	historyTitle.set_xalign(0.0f);
	root.pack_start(historyButton, Gtk::PACK_SHRINK);
	root.pack_start(historyTitle, Gtk::PACK_SHRINK);
	root.pack_start(historyScroll, Gtk::PACK_EXPAND_WIDGET);

	
	status.set_xalign(0.0f);
	status.set_line_wrap(true);
	root.pack_start(status, Gtk::PACK_SHRINK);
	root.pack_start(exitButton, Gtk::PACK_SHRINK);

	
	openButton.signal_clicked().connect(sigc::mem_fun(*this, &MainWindow::openFile));
	harshButton.signal_clicked().connect(sigc::bind(sigc::mem_fun(*this, &MainWindow::showRankings), true));
	easyButton.signal_clicked().connect(sigc::bind(sigc::mem_fun(*this, &MainWindow::showRankings), false));
	historyButton.signal_clicked().connect(sigc::mem_fun(*this, &MainWindow::showHistory));
	rankingView.signal_row_activated().connect(
		[this](const Gtk::TreeModel::Path&, Gtk::TreeViewColumn*) { showHistory(); });
	
	courseEntry.signal_activate().connect(sigc::bind(sigc::mem_fun(*this, &MainWindow::showRankings), true));
	exitButton.signal_clicked().connect([this] { cleanUp(); close(); });
	signal_delete_event().connect([this](GdkEventAny*) { cleanUp(); return false; });

	show_all_children();
}

MainWindow::~MainWindow()
{
	cleanUp();
}

//deleting all the stuff created 

void MainWindow::cleanUp()
{
	if (rankingStore) rankingStore->clear();
	if (historyStore) historyStore->clear();
	data.reset();          
}

void MainWindow::openFile()
{
	Gtk::FileChooserDialog dialog(*this, "Open MavGrades data", Gtk::FILE_CHOOSER_ACTION_OPEN);
	dialog.add_button("_Cancel", Gtk::RESPONSE_CANCEL);
	dialog.add_button("_Open", Gtk::RESPONSE_OK);

	Glib::RefPtr<Gtk::FileFilter> jsonFilter = Gtk::FileFilter::create();
	jsonFilter->set_name("JSON files");
	jsonFilter->add_pattern("*.json");
	dialog.add_filter(jsonFilter);
	Glib::RefPtr<Gtk::FileFilter> allFilter = Gtk::FileFilter::create();
	allFilter->set_name("All files");
	allFilter->add_pattern("*");
	dialog.add_filter(allFilter);

	if (dialog.run() != Gtk::RESPONSE_OK) return;
	const std::string filename = dialog.get_filename();
	dialog.hide();

	status.set_text("Loading " + filename + " ... please wait.");
	openButton.set_sensitive(false);
	while (Gtk::Main::events_pending()) Gtk::Main::iteration();

	std::unique_ptr<GradeData> loaded(new GradeData);
	std::string error;
	bool ok = loaded->load(filename, error);
	openButton.set_sensitive(true);
	if (!ok)
	{
		status.set_text("Load failed: " + error);
		Gtk::MessageDialog message(*this, "Could not load file", false, Gtk::MESSAGE_ERROR);
		message.set_secondary_text(error);
		message.run();
		return;
	}

	rankingStore->clear();
	historyStore->clear();
	data = std::move(loaded);
	fileLabel.set_text(filename);

	std::vector<int> years = data->years();
	std::string yearInfo;
	if (!years.empty()) yearInfo = " Data covers " + std::to_string(years.front()) + " to " + std::to_string(years.back()) + ".";
	status.set_text("Loaded " + std::to_string(data->size()) + " course sections." + yearInfo +
	                " Type a subject and course number, then press one of the \"Show 10 ...\" buttons.");
}

void MainWindow::showRankings(bool harshest)
{
	rankingStore->clear();
	historyStore->clear();
	if (!data) { status.set_text("Open a MavGrades file first."); return; }

	
	std::string subject = trimmed(subjectEntry.get_text());
	std::transform(subject.begin(), subject.end(), subject.begin(),
	               [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
	const std::string number = trimmed(courseEntry.get_text());
	if (subject.empty() || number.empty())
	{
		status.set_text("Type a subject (like CSE) and a course number (like 1326).");
		return;
	}

	std::vector<std::pair<std::string, std::string>> known = data->courseNumbers(subject);
	if (known.empty())
	{
		status.set_text("There is no subject \"" + subject + "\" in this file. Check the spelling (for example CSE, MATH, BLAW).");
		return;
	}
	bool found = false;
	for (const auto& c : known)
		if (c.first == number) found = true;
	if (!found)
	{
		std::string examples;
		for (std::size_t i = 0; i < known.size() && i < 8; ++i)
			examples += (i ? ", " : "") + known[i].first;
		status.set_text(subject + " has no course number \"" + number + "\" in this file. Some that exist: " + examples + ".");
		return;
	}

	int fromYear = 0, toYear = 9999;
	if (!readYear(fromEntry.get_text(), 0, fromYear) || !readYear(toEntry.get_text(), 9999, toYear))
	{
		status.set_text("Years must be 4 digits like 2022, or left blank.");
		return;
	}
	if (fromYear > toYear) std::swap(fromYear, toYear);
	const int minStudents = minStudentsSpin.get_value_as_int();

	std::vector<ProfessorStat> list =
		data->topProfessors(subject, number, harshest, minStudents, fromYear, toYear);
	lastSubject = subject;
	lastNumber = number;

	int rank = 1;
	for (const ProfessorStat& p : list)
	{
		Gtk::TreeModel::Row row = *(rankingStore->append());
		row[rankColumns.rank] = rank++;
		row[rankColumns.professor] = p.name;
		row[rankColumns.gpa] = twoDecimals(p.gpa);
		row[rankColumns.students] = std::to_string(p.students);
		row[rankColumns.sections] = std::to_string(p.sections);
	}

	std::string period = "all years";
	if (fromYear != 0 || toYear != 9999)
		period = (fromYear == 0 ? std::string("earliest") : std::to_string(fromYear)) + " - " +
		         (toYear == 9999 ? std::string("latest") : std::to_string(toYear));
	rankingTitle.set_text(std::string("Top 10 ") + (harshest ? "harshest" : "easiest") + " graders for " +
	                      subject + " " + number + "  (" + period + ")");
	if (list.empty())
		status.set_text("No professor taught " + subject + " " + number + " to at least " +
		                std::to_string(minStudents) + " graded students (" + period +
		                "). Try a smaller minimum or a wider year range.");
	else
		status.set_text("GPA = average of A=4, B=3, C=2, D=1, F=0 over all students graded (W, Q, P, I are ignored). "
		                "Harshest = lowest GPA, easiest = highest. Select a professor and press the button below "
		                "(or double-click) to see how they changed over time.");
}

void MainWindow::showHistory()
{
	historyStore->clear();
	if (!data) return;
	Gtk::TreeModel::iterator selected = rankingView.get_selection()->get_selected();
	if (!selected)
	{
		status.set_text("Select a professor in the top 10 list first.");
		return;
	}
	const std::string professor = Glib::ustring((*selected)[rankColumns.professor]);
	
	const std::string subject = lastSubject;
	const std::string number = lastNumber;

	std::vector<TermStat> terms = data->history(subject, number, professor);
	double previous = 0.0;
	bool first = true;
	for (const TermStat& t : terms)
	{
		Gtk::TreeModel::Row row = *(historyStore->append());
		row[historyColumns.term] = t.term;
		row[historyColumns.gpa] = twoDecimals(t.gpa);
		if (first) row[historyColumns.change] = "-";
		else
		{
			double diff = t.gpa - previous;
			row[historyColumns.change] = (diff >= 0 ? "+" : "") + twoDecimals(diff);
		}
		row[historyColumns.students] = std::to_string(t.students);
		row[historyColumns.courseGpa] = twoDecimals(t.courseGpa);
		previous = t.gpa;
		first = false;
	}

	historyTitle.set_text("Change over time: " + professor + " in " + subject + " " + number);
	if (terms.size() < 2)
		status.set_text("Only " + std::to_string(terms.size()) + " term(s) of data for this professor in this course, so there is no trend to show.");
	else
	{
		double change = terms.back().gpa - terms.front().gpa;
		status.set_text(professor + ": GPA went from " + twoDecimals(terms.front().gpa) + " (" + terms.front().term +
		                ") to " + twoDecimals(terms.back().gpa) + " (" + terms.back().term + "), a change of " +
		                (change >= 0 ? "+" : "") + twoDecimals(change) +
		                ". The last column shows what all professors of this course gave that term, for comparison.");
	}
}
