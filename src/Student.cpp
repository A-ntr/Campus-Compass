#include "Student.h"
#include <string>

bool Student::unenroll(std::string classCode) {
  if (enrolledClasses.find(classCode) == enrolledClasses.end()) return false;
  enrolledClasses.erase(classCode);
  return true;
}

bool Student::enroll(std::string classCode) {
  if (enrolledClasses.find(classCode) != enrolledClasses.end()) return false;
  enrolledClasses.insert(classCode);
  return true;
}