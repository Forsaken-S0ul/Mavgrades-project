#pragma once

#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>
#include "course.hpp"


struct ProfessorStat
{
	std::string name;
	double gpa = 0.0;
	int students = 0;
	int sections = 0;
};


struct TermStat
{
	std::string term;
	int termKey = 0;
	double gpa = 0.0;          // for this specific professor not to be confused with course gpa
	int students = 0;
	double courseGpa = 0.0;    // every professor teaching the course in this specific semester not to be confused with gpa
	int courseStudents = 0;
};


class GradeData
{
	public:
	bool load(const std::string& filename, std::string& error);

	std::size_t size() const { return sections.size(); }
	std::vector<std::string> subjects() const;
	// (course number, title) pairs for a subject, sorted by number
	std::vector<std::pair<std::string, std::string>> courseNumbers(const std::string& subject) const;
	std::vector<int> years() const;

	std::vector<ProfessorStat> topProfessors(const std::string& subject, const std::string& number,
	                                         bool harshest, int minStudents,
	                                         int fromYear, int toYear,
	                                         std::size_t limit = 10) const;

	std::vector<TermStat> history(const std::string& subject, const std::string& number,
	                              const std::string& professor) const;

	private:
	std::vector<course> sections;
	std::map<std::string, std::map<std::string, std::string>> catalog; 
	std::set<int> yearSet;
};
