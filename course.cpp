#include "course.hpp"
#include "json.hpp"


static int toInt(const nlohmann::json& v)
{
	try
	{
		if (v.is_number()) return v.get<int>();
		if (v.is_string()) return std::stoi(v.get<std::string>());
	}
	catch (...) {}
	return 0;
}

course::course(const nlohmann::json& d)
{
	courseSubject = d.value("subject_id", "");
	courseNumber  = d.value("course_number", "");
	courseTitle   = d.value("course_title", "");
	sectionNumber = d.value("section_number", "");
	year          = d.value("year", "");
	semester      = d.value("semester", "");

	for (int i = 1; i <= 5; ++i)
	{
		std::string name = d.value("instructor" + std::to_string(i), "");
		if (!name.empty()) instructors.push_back(name);
	}

	if (d.contains("grades") && d["grades"].is_object())
	{
		const nlohmann::json& g = d["grades"];
		if (g.contains("A")) gradeA = toInt(g["A"]);
		if (g.contains("B")) gradeB = toInt(g["B"]);
		if (g.contains("C")) gradeC = toInt(g["C"]);
		if (g.contains("D")) gradeD = toInt(g["D"]);
		if (g.contains("F")) gradeF = toInt(g["F"]);
	}
}

std::string course::shortName() const
{
	return courseSubject + " " + courseNumber;
}

std::string course::termName() const
{
	return year + " " + semester;
}

int course::yearValue() const
{
	try { return std::stoi(year); } catch (...) { return 0; }
}

int course::termKey() const
{
	int order = 0;
	if (semester == "Spring") order = 1;
	else if (semester == "Summer") order = 2;
	else if (semester == "Fall") order = 3;
	return yearValue() * 10 + order;
}

int course::gradedStudents() const
{
	return gradeA + gradeB + gradeC + gradeD + gradeF;
}

int course::gradePoints() const
{
	return 4 * gradeA + 3 * gradeB + 2 * gradeC + 1 * gradeD;
}

bool course::taughtBy(const std::string& name) const
{
	for (const std::string& i : instructors)
		if (i == name) return true;
	return false;
}
