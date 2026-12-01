#pragma once
#include <string>
#include <unordered_map>
#include <vector>
#include <utility>
#include "Student.h"
#include "Class.h"
#include <set>
#include <unordered_set>
#include "Edge.h"
#include <queue>
#include <functional>
#include <regex>

using namespace std;

class CampusCompass {
private:
    // Think about what member variables you need to initialize
    // perhaps some graph representation?
    unordered_map<int, vector<Edge>> graph;
    unordered_map<string, Class> classes;
    unordered_map<int, Student> students;
public:
    // Think about what helper functions you will need in the algorithm
    CampusCompass() = default; // constructor
    bool ParseCSV(const string &edges_filepath, const string &classes_filepath);
    bool ParseCommand(const string &command);
    int getWeight(int v1, int v2) const;
    bool insert(string name, int id, int locID, set<string> classCodes);
    bool remove(int id);
    unordered_set<int> getEnrolledStudentID(string classCode) const;
    set<string> getEnrolledClassCode(int studentID) const;
    bool dropClass(int id, string classCode);
    bool replaceClass(int id, string classCode1, string classCode2); 
    bool removeClass(string classCode);

    bool toggleEdgesClosure(int v1, int v2);
    string checkEdgeStatus(int v1, int v2) const;
    bool hasDirectEdge(int v1, int v2) const;
    bool isConnected(int v1, int v2) const;
    unordered_map<int,int> shortestTimes(int v) const;
    bool printShortestEdges(int id) const;
    bool printStudentZone(int id) const;

};
