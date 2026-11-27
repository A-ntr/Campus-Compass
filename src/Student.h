#pragma once
#include <set>
#include "Class.h"
struct Student {
  int id;
  std::string name;
  std::set<std::string> enrolledClasses;
  Student(int id, std::string name, std::set<std::string> enrolledClasses) : id(id), name(name), enrolledClasses(enrolledClasses) {}
};