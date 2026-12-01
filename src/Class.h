#pragma once
#include <unordered_set>
#include "Student.h"
#include <string>
struct Class {
  std::string code;
  int locationID;
  std::unordered_set<int> enrolledStudents;
  bool unenroll(int studentID);
  bool enroll(int studentID);
};