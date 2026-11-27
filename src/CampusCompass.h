#pragma once
#include <string>
#include <unordered_map>
#include <vector>
#include <utility>
#include "Student.h"
#include "Class.h"

using namespace std;

class CampusCompass {
private:
    // Think about what member variables you need to initialize
    // perhaps some graph representation?
    unordered_map<int, vector<pair<int, int>>> graph;
    unordered_map<string, Class> classes;
    unordered_map<int, Student> students;
public:
    // Think about what helper functions you will need in the algorithm
    CampusCompass(); // constructor
    bool ParseCSV(const string &edges_filepath, const string &classes_filepath);
    bool ParseCommand(const string &command);
};
