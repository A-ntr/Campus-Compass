#include "Class.h"
#include <string>

bool Class::unenroll(int studentID) {
  if (enrolledStudents.find(studentID) == enrolledStudents.end()) return false;
  enrolledStudents.erase(studentID);
  return true;
}

bool Class::enroll(int studentID) {
  if (enrolledStudents.find(studentID) != enrolledStudents.end()) return false;
  enrolledStudents.insert(studentID);
  return true;
}