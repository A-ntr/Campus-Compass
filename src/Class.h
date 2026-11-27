#pragma once
#include <unordered_set>
#include "Student.h"
struct Class {
  std::string code;
  int locationID;
  std::unordered_set<std::string> enrolledStudents;
};