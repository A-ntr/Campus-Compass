#pragma once
#include <set>
#include "Class.h"
#include <string>
struct Student {
  int id;
  std::string name;
  int residentLocID;
  std::set<std::string> enrolledClasses = {};
  Student(int id, std::string name, int locID, std::set<std::string> enrolledClasses) : id(id), name(name), residentLocID(locID), enrolledClasses(enrolledClasses) {}
  bool unenroll(std::string classCode);
  bool enroll(std::string classCode);
  
};