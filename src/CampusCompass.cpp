#include "CampusCompass.h"
#include <cctype>
#include <climits>
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>

using namespace std;



bool CampusCompass::ParseCSV(const string &edges_filepath, const string &classes_filepath) {

    // Edges file
    ifstream file(edges_filepath);
    if (!file.is_open()) {
        cerr << "Error: Unable to open file at " << edges_filepath << endl;
        return false;
    }
    // Parse the edges file
    string line;
    // Skip the first line (header)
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

        // Location ID 2
        getline(ss, token, ',');
        locID_2 = token.empty() ? 0 : stoi(token);

        // Name 1 & 2
        getline(ss, token, ',');
        getline(ss, token, ',');

        // Time: Weight
        getline(ss, token, ',');
        time = token.empty() ? 0 : stoi(token);

        Edge edge1 = {locID_2, time, false};
        Edge edge2 = {locID_1, time, false};
        graph[locID_1].push_back(edge1); // graph from vertex locID_1 to locID_2 has edge weight of time
        graph[locID_2].push_back(edge2); // for undirected graph
    }
    file.close();

    // Classes file
    file.open(classes_filepath);
    if (!file.is_open()) {
        cerr << "Error: Unable to open file at " << classes_filepath << endl;
        return false;
    }
    // Parse the classes file
    line = "";
    // Skip the first line (header)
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

int CampusCompass::getWeight(int u, int v) const {
    // it->first = key, it->second = vector<Edge>
    auto it = graph.find(u);
    if (it != graph.end()) { // key u exists in graph
        for (const auto& edge : it->second) {
            if (edge.neighborID == v) return edge.weight;
        }
    }
    // if not edge
    return -1;
}

// Insert student
bool CampusCompass::insert(string name, int id, int locID, set<string> classCodes) {
    auto it = students.emplace(id, Student(id, name, locID, classCodes));
    if (it.second == false) return false; //already exists
    // enroll students to each class
    for(const auto& code:classCodes) {
        classes[code].enrolledStudents.insert(id);
    }
    return true;
}
 // Remove student
bool CampusCompass::remove(int id) {
    auto it = students.find(id);
    if (it == students.end()) return false; //does not exists
    auto student = it->second; // it->second = Student obj
    // unenroll student from all their enrolled classes
    for(const auto& code:student.enrolledClasses) {
        classes[code].enrolledStudents.erase(id);
    }
    students.erase(id);
    return true;
}

// Getting set of students enrolled in a class
unordered_set<int> CampusCompass::getEnrolledStudentID(string classCode) const {
    return classes.find(classCode)->second.enrolledStudents;
}

// Getting set of enrolled course IDs from a student
set<string> CampusCompass::getEnrolledClassCode(int studentID) const {
    return students.find(studentID)->second.enrolledClasses;
}

// dropClass STUDENT_ID CLASSCODE
bool CampusCompass::dropClass(int id, string classCode) {
    if (students.find(id) == students.end()) return false;
    if (classes.find(classCode) == classes.end()) return false;
    auto& student = students.find(id)->second;
    if (student.enrolledClasses.find(classCode) == student.enrolledClasses.end()) return false;

    // unenrolling from structs
    classes[classCode].unenroll(id);
    student.unenroll(classCode);

    // remove student if has 0 classes
    if (student.enrolledClasses.empty()) remove(id);
    return true;
}

// replaceClass STUDENT_ID CLASSCODE_1 CLASSCODE_2
bool CampusCompass::replaceClass(int id, string classCode1, string classCode2) {
    bool validID = students.find(id) != students.end();
    bool validClassCode1 = classes.find(classCode1) != classes.end();
    bool validClassCode2 = classes.find(classCode2) != classes.end();
    if (!validID || !validClassCode1 || !validClassCode2) return false;
    set<string> studentEnrolledClasses = students.find(id)->second.enrolledClasses;
    bool notEnrolledClass1 = studentEnrolledClasses.find(classCode1) == studentEnrolledClasses.end();
    bool alrEnrolledClass2 = studentEnrolledClasses.find(classCode2) != studentEnrolledClasses.end();
    if(!notEnrolledClass1 && !alrEnrolledClass2) {
        students.find(id)->second.enroll(classCode2);
        classes[classCode2].enroll(id);
        students.find(id)->second.unenroll(classCode1);
        classes[classCode1].unenroll(id);
        return true;
    }
    
    return false;
}  

// removeClass CLASSCODE
bool CampusCompass::removeClass(string classCode) {
    if (classes.find(classCode) == classes.end()) return false;

    unordered_set<int> enrolledStudentID = getEnrolledStudentID(classCode);

    // No students enrolled -> unsuccessful
    if (enrolledStudentID.empty()) return false;

    int count = 0;
    for (const int studentID : enrolledStudentID) {
        auto& student = students.find(studentID)->second;
        student.unenroll(classCode); // update the student's side of the link
        count++;

        // student left with 0 classes -> remove them entirely
        if (student.enrolledClasses.empty()) {
            students.erase(studentID);
        }
    }

    classes.erase(classCode);
    cout << count << endl;
    return true;
}

// toggleEdgesClosure N LOCATION_ID_X LOCATION_ID_Y ... LOCATION_ID_A LOCATION_ID_B
bool CampusCompass::toggleEdgesClosure(int v1, int v2) {
    if (!hasDirectEdge(v1, v2)) return false; // edge DNE
    // v1 to v2
    const auto& it = graph.find(v1); // it->second = vector<Edge>
    // if valid key
    if(it == graph.end()) return false; // key/vertex DNE
    for (auto& edge : graph[v1]) {
        if (edge.neighborID == v2) {
            edge.closed = !edge.closed;
        }
    }
    // v2 to v1
    const auto& it2 = graph.find(v2); // it->second = vector<Edge>
    // if valid key
    if(it2 == graph.end()) return false; // key/vertex DNE
    for (auto& edge : graph[v2]) {
        if (edge.neighborID == v1) {
            edge.closed = !edge.closed;
        }
    }
    return true;
}

// checkEdgeStatus LOCATION_ID_X LOCATION_ID_Y
string CampusCompass::checkEdgeStatus(int v1, int v2) const {
    if (!hasDirectEdge(v1, v2)) return "DNE"; // edge DNE
    const auto& it = graph.find(v1); // it->second = vector<Edge>
    // if valid key
    if(it == graph.end()) return "DNE"; // key/vertex DNE
    for (const auto& edge : it->second) {
        if (edge.neighborID == v2) return edge.closed ? "closed" : "open";
    }
    return "";
}
// hasDirectEdge LOCATION_ID_1 LOCATION_ID_2
// true iff a direct edge v1-v2 exists in the graph (open OR closed)
bool CampusCompass::hasDirectEdge(int v1, int v2) const {
    const auto& it = graph.find(v1); // it->second = vector<Edge>
    if (it == graph.end()) return false; // vertex DNE
    for (const auto& edge : it->second) {
        if (edge.neighborID == v2) return true;
    }
    return false;
}

// isConnected LOCATION_ID_1 LOCATION_ID_2
// true iff v2 is reachable from v1 using only currently OPEN edges (any path)
bool CampusCompass::isConnected(int v1, int v2) const {
    if (v1 == v2) return true; // a vertex is trivially reachable from itself
    unordered_map<int,int> dist = shortestTimes(v1); // -1 = unreachable over open edges
    const auto& it = dist.find(v2);
    if (it == dist.end()) return false; // v2 not a node in the graph
    return it->second != -1;
}

// shortestTimes
unordered_map<int,int> CampusCompass::shortestTimes(int v) const {
    unordered_map<int,int> dist;
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
    for (const auto& [locID, edges] : graph) {
        dist[locID] = INT_MAX;
    }
    dist[v] = 0;
    pq.push({0, v});
    while (!pq.empty()) {
        int d = pq.top().first;
        int u = pq.top().second;
        pq.pop();
        if (d > dist[u]) continue;
        if (graph.find(u) == graph.end()) continue;
        for (const auto& edge : graph.find(u)->second) {
            if (edge.closed) continue;
            int id = edge.neighborID;
            if (dist[u] != INT_MAX && dist[u] + edge.weight < dist[id]) {
                dist[id] = dist[u] + edge.weight;
                pq.push({dist[id], id});
            }
        }
    }
    for (auto& [id, time] : dist) {
        if (time == INT_MAX) time = -1;
    }
    return dist;
}

// printShortestEdges ID
bool CampusCompass::printShortestEdges(int id) const {
    if (students.find(id) == students.end()) return false;
    const auto& student = students.find(id)->second;
    auto shortestEdges = shortestTimes(student.residentLocID);
    string out = "Time For Shortest Edges: " + student.name + "\n";
    for (const auto& classCode : getEnrolledClassCode(student.id)) {
        const auto& cls = classes.find(classCode)->second;
        out += classCode + ": " + to_string(shortestEdges.at(cls.locationID)) + "\n";
    }
    cout << out;
    return true;
}

// printStudentZone ID
bool CampusCompass::printStudentZone(int id) const {
    if (students.find(id) == students.end()) return false;
    const auto& student = students.find(id)->second;

    // 1. Dijkstra from residence to track shortest paths (parent pointers)
    unordered_map<int, int> dist;
    unordered_map<int, int> parent;
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
    for (const auto& [locID, edges] : graph) {
        dist[locID] = INT_MAX;
    }
    dist[student.residentLocID] = 0;
    pq.push({0, student.residentLocID});
    while (!pq.empty()) {
        int d = pq.top().first;
        int u = pq.top().second;
        pq.pop();
        if (d > dist[u]) continue;
        if (graph.find(u) == graph.end()) continue;
        for (const auto& edge : graph.find(u)->second) {
            if (edge.closed) continue;
            int v = edge.neighborID;
            if (dist[u] != INT_MAX && dist[u] + edge.weight < dist[v]) {
                dist[v] = dist[u] + edge.weight;
                parent[v] = u;
                pq.push({dist[v], v});
            }
        }
    }

    // Collect all vertices along shortest paths to reachable classes
    unordered_set<int> zoneVertices;
    zoneVertices.insert(student.residentLocID);
    for (const auto& classCode : getEnrolledClassCode(student.id)) {
        const auto& cls = classes.find(classCode)->second;
        auto it = dist.find(cls.locationID);
        if (it == dist.end() || it->second == INT_MAX) continue; // unreachable
        int curr = cls.locationID;
        while (curr != student.residentLocID) {
            zoneVertices.insert(curr);
            curr = parent[curr];
        }
    }

    // 2 & 3. Prim's MST over the induced subgraph of zoneVertices (open edges only)
    unordered_set<int> visited;
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> mstPQ;
    mstPQ.push({0, student.residentLocID});
    int totalCost = 0;
    while (!mstPQ.empty() && visited.size() < zoneVertices.size()) {
        int w = mstPQ.top().first;
        int u = mstPQ.top().second;
        mstPQ.pop();
        if (visited.find(u) != visited.end()) continue;
        visited.insert(u);
        totalCost += w;
        if (graph.find(u) == graph.end()) continue;
        for (const auto& edge : graph.find(u)->second) {
            if (edge.closed) continue;
            if (zoneVertices.find(edge.neighborID) == zoneVertices.end()) continue;
            if (visited.find(edge.neighborID) == visited.end()) {
                mstPQ.push({edge.weight, edge.neighborID});
            }
        }
    }

    cout << "Student Zone Cost For " << student.name << ": " << totalCost << "\n";
    return true;
}


bool CampusCompass::ParseCommand(const string &command) {
    static const regex ufIDRegex("^[0-9]{8}$");
    static const regex nameRegex("^[A-Za-z ]+$");
    static const regex numRegex("^[0-9]+$");
    static const regex classCodeRegex("^[A-Z]{3}[0-9]{4}$");

    string line = command;
    if (!line.empty() && line.back() == '\r') {
        line.pop_back();
    }

    istringstream iss(line);
    auto fail = [&]() {
        cout << "unsuccessful\n";
        return false;
    };
    auto hasExtraTokens = [&]() {
        string extra;
        return static_cast<bool>(iss >> extra);
    };
    auto parseNonNegInt = [&](const string &s, int &out) {
        if (!regex_match(s, numRegex)) return false;
        try {
            size_t idx = 0;
            long long val = stoll(s, &idx);
            if (idx != s.size() || val > INT_MAX) return false;
            out = static_cast<int>(val);
            return true;
        } catch (...) {
            return false;
        }
    };

    string cmd;
    if (!(iss >> cmd)) {
        return fail();
    }

    if (cmd == "insert") {
        iss >> ws;
        if (iss.peek() != '"') return fail();
        iss.get(); // consume opening quote

        string name;
        if (!getline(iss, name, '"') || iss.eof()) return fail();

        int nextChar = iss.peek();
        if (nextChar == EOF || !isspace(static_cast<unsigned char>(nextChar))) return fail();

        if (!regex_match(name, nameRegex) || name.find_first_not_of(' ') == string::npos) {
            return fail();
        }

        string idStr, locStr, nStr;
        if (!(iss >> idStr >> locStr >> nStr)) return fail();

        int locID = 0;
        int n = 0;
        if (!regex_match(idStr, ufIDRegex) || !parseNonNegInt(locStr, locID) || !parseNonNegInt(nStr, n)) {
            return fail();
        }
        if (n < 1 || n > 6) return fail();

        set<string> classCodes;
        for (int i = 0; i < n; ++i) {
            string code;
            if (!(iss >> code)) return fail();
            if (!regex_match(code, classCodeRegex)) return fail();
            if (!classCodes.insert(code).second) return fail();
        }
        if (hasExtraTokens()) return fail();

        bool ok = insert(name, stoi(idStr), locID, classCodes);
        cout << (ok ? "successful" : "unsuccessful") << "\n";
        return ok;
    }

    if (cmd == "remove") {
        string idStr;
        if (!(iss >> idStr) || hasExtraTokens()) return fail();
        if (!regex_match(idStr, ufIDRegex)) return fail();

        bool ok = remove(stoi(idStr));
        cout << (ok ? "successful" : "unsuccessful") << "\n";
        return ok;
    }

    if (cmd == "dropClass") {
        string idStr, classCode;
        if (!(iss >> idStr >> classCode) || hasExtraTokens()) return fail();
        if (!regex_match(idStr, ufIDRegex) || !regex_match(classCode, classCodeRegex)) return fail();

        bool ok = dropClass(stoi(idStr), classCode);
        cout << (ok ? "successful" : "unsuccessful") << "\n";
        return ok;
    }

    if (cmd == "replaceClass") {
        string idStr, classCode1, classCode2;
        if (!(iss >> idStr >> classCode1 >> classCode2) || hasExtraTokens()) return fail();
        if (!regex_match(idStr, ufIDRegex) || !regex_match(classCode1, classCodeRegex) || !regex_match(classCode2, classCodeRegex)) {
            return fail();
        }

        bool ok = replaceClass(stoi(idStr), classCode1, classCode2);
        cout << (ok ? "successful" : "unsuccessful") << "\n";
        return ok;
    }

    if (cmd == "removeClass") {
        string classCode;
        if (!(iss >> classCode) || hasExtraTokens()) return fail();
        if (!regex_match(classCode, classCodeRegex)) return fail();

        bool ok = removeClass(classCode);
        if (!ok) {
            cout << "unsuccessful\n";
        }
        return ok;
    }

    if (cmd == "toggleEdgesClosure") {
        string nStr;
        int n = 0;
        if (!(iss >> nStr) || !parseNonNegInt(nStr, n) || n <= 0) return fail();

        vector<pair<int, int>> edges;
        edges.reserve(n);
        for (int i = 0; i < n; ++i) {
            string s1, s2;
            int v1 = 0, v2 = 0;
            if (!(iss >> s1 >> s2) || !parseNonNegInt(s1, v1) || !parseNonNegInt(s2, v2)) {
                return fail();
            }
            edges.emplace_back(v1, v2);
        }
        if (hasExtraTokens()) return fail();

        for (const auto &[v1, v2] : edges) {
            if (getWeight(v1, v2) == -1) return fail();
        }
        for (const auto &[v1, v2] : edges) {
            if (!toggleEdgesClosure(v1, v2)) return fail();
        }
        cout << "successful\n";
        return true;
    }

    if (cmd == "checkEdgeStatus") {
        string s1, s2;
        int v1 = 0, v2 = 0;
        if (!(iss >> s1 >> s2) || hasExtraTokens()) return fail();
        if (!parseNonNegInt(s1, v1) || !parseNonNegInt(s2, v2)) return fail();

        cout << checkEdgeStatus(v1, v2) << "\n";
        return true;
    }

    if (cmd == "isConnected") {
        string s1, s2;
        int v1 = 0, v2 = 0;
        if (!(iss >> s1 >> s2) || hasExtraTokens()) return fail();
        if (!parseNonNegInt(s1, v1) || !parseNonNegInt(s2, v2)) return fail();

        bool ok = isConnected(v1, v2);
        cout << (ok ? "successful" : "unsuccessful") << "\n";
        return ok;
    }

    if (cmd == "printShortestEdges") {
        string idStr;
        if (!(iss >> idStr) || hasExtraTokens()) return fail();
        if (!regex_match(idStr, ufIDRegex)) return fail();

        bool ok = printShortestEdges(stoi(idStr));
        if (!ok) {
            cout << "unsuccessful\n";
        }
        return ok;
    }

    if (cmd == "printStudentZone") {
        string idStr;
        if (!(iss >> idStr) || hasExtraTokens()) return fail();
        if (!regex_match(idStr, ufIDRegex)) return fail();

        bool ok = printStudentZone(stoi(idStr));
        if (!ok) {
            cout << "unsuccessful\n";
        }
        return ok;
    }

    return fail();
}

