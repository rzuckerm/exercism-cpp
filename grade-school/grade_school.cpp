#include "grade_school.h"
#include <algorithm>

namespace grade_school
{
school::school()
{
}

const std::map<int, std::vector<std::string>>& school::roster() const
{
    return students;
}

void school::add(const std::string &name, int grade)
{
    if (names.insert(name).second) {
        auto &students_in_grade = students[grade];
        auto it = std::lower_bound(students_in_grade.begin(), students_in_grade.end(), name);
        students_in_grade.insert(it, name);
    }
}

std::vector<std::string> school::grade(int grade) const
{
    auto iter = students.find(grade);
    return (iter == students.end()) ? std::vector<std::string>() : iter->second;
}
} // namespace grade_school
