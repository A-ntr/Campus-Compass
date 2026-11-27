#include "CampusCompass.h"
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>

using namespace std;

CampusCompass::CampusCompass() {
    // initialize your object
    unordered_map<int, vector<pair<int, int>>> graph;
    unordered_map<string, Class> classes;
    unordered_map<int, Student> students;
}

bool CampusCompass::ParseCSV(const string &edges_filepath, const string &classes_filepath) {

    // Edges file
    ifstream file(edges_filepath);
    if (!file.is_open()) {
        cerr << "Error: Unable to open file at " << edges_filepath << endl;
        return false;
    }
        // Parsing
    string line;
        // Skip first line (header)
    if (!getline(file, line)) {
        cerr << "Error: Empty CSV file." << endl;
        return false;
    }
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string token; // string value placeholder for numerical data type
        int locID_1; // 1st, from vertex
        int locID_2; // 2nd, to vertex
        int time; // weight
        // Location ID 1
        getline(ss, token, ',');
        locID_1 = token.empty() ? 0 : stoi(token);

        // Location ID 1
        getline(ss, token, ',');
        locID_2 = token.empty() ? 0 : stoi(token);

        // Name 1 & 2
        getline(ss, token, ',');
        getline(ss, token, ',');

        // Time: Weight
        getline(ss, token, ',');
        time = token.empty() ? 0 : stoi(token);

        graph[locID_1].push_back({locID_2, time}); // graph from vertex locID_1 to locID_2 has edge weight of time
    }
    file.close();

    // Classes file
    file.open(classes_filepath);
    if (!file.is_open()) {
        cerr << "Error: Unable to open file at " << classes_filepath << endl;
        return false;
    }
        // Parsing
    line = "";
        // Skip first line (header)
    if (!getline(file, line)) {
        cerr << "Error: Empty CSV file." << endl;
        return false;
    }
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string token; // string value placeholder for numerical data type
        string classCode; // to store class code to put into the map of classes
        Class course; // empty class
        // Class code
        getline(ss, classCode, ',');
        course.code = classCode;

        // Location ID
        getline(ss, token, ',');
        course.locationID = token.empty() ? 0 : stoi(token);

        // Start Time
        getline(ss, token, ',');
        // End Time
        getline(ss, token, ',');

        classes[classCode] = course;
    }
    file.close();
    // return boolean based on whether parsing was successful or not
    return true;
}

bool CampusCompass::ParseCommand(const string &command) {
    // do whatever regex you need to parse validity
    // hint: return a boolean for validation when testing. For example:
    bool is_valid = true; // replace with your actual validity checking

    return is_valid;
}
