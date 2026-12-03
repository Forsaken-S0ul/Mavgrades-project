#pragma once

#include <string>
#include <vector>
#include "json.hpp"


class course
{
	public:
	std::string courseSubject;
	std::string courseNumber;
	std::string courseTitle;
	std::string sectionNumber;
	std::string year;
	std::string semester;
	std::vector<std::string> instructors;   
	int gradeA = 0, gradeB = 0, gradeC = 0, gradeD = 0, gradeF = 0;

	public:
	course(const nlohmann::json& j);

	std::string shortName() const;      // "CSE 1326"
	std::string termName() const;       // "2024 Fall"
	int yearValue() const;            
	int termKey() const;                
	int gradedStudents() const;         
	int gradePoints() const;            
	bool taughtBy(const std::string& name) const;
};
