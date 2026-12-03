#include "gradedata.hpp"

#include <algorithm>
#include <fstream>
#include "json.hpp"

bool GradeData::load(const std::string& filename, std::string& error)
{
	sections.clear();
	catalog.clear();
	yearSet.clear();

	std::ifstream in(filename);
	if (!in)
	{
		error = "Could not open the selected file.";
		return false;
	}

	nlohmann::json root;
	try
	{
		root = nlohmann::json::parse(in);
	}
	catch (const nlohmann::json::exception& e)
	{
		error = std::string("The file is not valid JSON: ") + e.what();
		return false;
	}

	
	auto addSection = [this](const nlohmann::json& item)
	{
		if (!item.is_object() || !item.contains("subject_id")) return;
		course c(item);
		if (c.gradedStudents() <= 0) return;  
		std::string& title = catalog[c.courseSubject][c.courseNumber];
		if (title.empty()) title = c.courseTitle;
		yearSet.insert(c.yearValue());
		sections.push_back(c);
	};

	if (!root.is_array())
	{
		error = "Unexpected file layout: expected a JSON list of grade records.";
		return false;
	}
	for (const nlohmann::json& block : root)
	{
		if (block.is_array())
			for (const nlohmann::json& item : block) addSection(item);
		else
			addSection(block);
	}

	if (sections.empty())
	{
		error = "No usable grade records were found in that file.";
		return false;
	}
	return true;
}

std::vector<std::string> GradeData::subjects() const
{
	std::vector<std::string> out;
	for (const auto& s : catalog) out.push_back(s.first);  
	return out;
}

std::vector<std::pair<std::string, std::string>> GradeData::courseNumbers(const std::string& subject) const
{
	std::vector<std::pair<std::string, std::string>> out;
	auto it = catalog.find(subject);
	if (it != catalog.end())
		for (const auto& n : it->second) out.push_back(n);
	return out;
}

std::vector<int> GradeData::years() const
{
	return std::vector<int>(yearSet.begin(), yearSet.end());
}

std::vector<ProfessorStat> GradeData::topProfessors(const std::string& subject, const std::string& number,
                                                    bool harshest, int minStudents,
                                                    int fromYear, int toYear,
                                                    std::size_t limit) const
{
	struct Total { long points = 0; int students = 0; int sections = 0; };
	std::map<std::string, Total> totals;

	for (const course& c : sections)
	{
		if (c.courseSubject != subject || c.courseNumber != number) continue;
		int y = c.yearValue();
		if (y < fromYear || y > toYear) continue;
		
		for (const std::string& prof : c.instructors)
		{
			Total& t = totals[prof];
			t.points += c.gradePoints();
			t.students += c.gradedStudents();
			t.sections += 1;
		}
	}

	std::vector<ProfessorStat> list;
	for (const auto& entry : totals)
	{
		if (entry.second.students < minStudents) continue;
		ProfessorStat p;
		p.name = entry.first;
		p.students = entry.second.students;
		p.sections = entry.second.sections;
		p.gpa = static_cast<double>(entry.second.points) / entry.second.students;
		list.push_back(p);
	}

	std::sort(list.begin(), list.end(), [harshest](const ProfessorStat& a, const ProfessorStat& b)
	{
		if (a.gpa != b.gpa) return harshest ? a.gpa < b.gpa : a.gpa > b.gpa;
		if (a.students != b.students) return a.students > b.students;
		return a.name < b.name;
	});

	if (list.size() > limit) list.resize(limit);
	return list;
}

std::vector<TermStat> GradeData::history(const std::string& subject, const std::string& number,
                                         const std::string& professor) const
{
	struct Total { long points = 0; int students = 0; long coursePoints = 0; int courseStudents = 0; std::string name; };
	std::map<int, Total> byTerm;      

	for (const course& c : sections)
	{
		if (c.courseSubject != subject || c.courseNumber != number) continue;
		Total& t = byTerm[c.termKey()];
		t.name = c.termName();
		t.coursePoints += c.gradePoints();
		t.courseStudents += c.gradedStudents();
		if (c.taughtBy(professor))
		{
			t.points += c.gradePoints();
			t.students += c.gradedStudents();
		}
	}

	std::vector<TermStat> out;
	for (const auto& entry : byTerm)
	{
		const Total& t = entry.second;
		if (t.students <= 0) continue;   
		TermStat s;
		s.term = t.name;
		s.termKey = entry.first;
		s.students = t.students;
		s.gpa = static_cast<double>(t.points) / t.students;
		s.courseStudents = t.courseStudents;
		s.courseGpa = static_cast<double>(t.coursePoints) / t.courseStudents;
		out.push_back(s);
	}
	return out;
}
