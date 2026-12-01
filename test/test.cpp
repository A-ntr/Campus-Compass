#include <catch2/catch_test_macros.hpp>
#include <iostream>

// change if you choose to use a different header name
#include "CampusCompass.h"
#include "Class.h"
#include "Student.h"

using namespace std;

// the syntax for defining a test is below. It is important for the name to be
// unique, but you can group multiple tests with [tags]. A test can have
// [multiple][tags] using that syntax.

// Helper to capture cout from execute()
// static std::string runCommand(CampusCompass& compass, const std::string& cmd) {
//   stringstream buffer;
//   streambuf* prev = cout.rdbuf(buffer.rdbuf());
//   compass.ParseCommand(cmd);
//   cout.rdbuf(prev);
//   return buffer.str();
// }

/*
CampusCompass Testing
*/
// Test 1: parseCSV correct path
TEST_CASE("CampusCompass::ParseCSV Correct path", "[CampusCompass][ParseCSV][getWeight]") {
  // Object initialization
  CampusCompass compass;
  std::string edgesPath = "./data/edges.csv";
  std::string classesPath = "./data/classes.csv";
  bool parsed = compass.ParseCSV(edgesPath, classesPath);
  REQUIRE(parsed == true);

  // Check if graph and classes are initialized correctly
  // by calling getWeight
  // Check if edge exists by CampusCompass::getWeight
  // LocationID_1 = 1, LocationID_2 = 2, expected time (weight) = 3
  REQUIRE(compass.getWeight(1, 2) == 3);
  REQUIRE(compass.getWeight(2, 1) == 3);

  // LocationID_1 = 1, LocationID_2 = 3, expected weight = -1
  REQUIRE(compass.getWeight(1, 3) == -1);
  
}

// Test 2: CampusCompass::insert general test
TEST_CASE("CampusCompass::insert successful and failed insertions", "[CampusCompass][insert]") {
  // Object initialization
  CampusCompass compass;
  std::string edgesPath = "./data/edges.csv";
  std::string classesPath = "./data/classes.csv";
  compass.ParseCSV(edgesPath, classesPath);
  
  // Inserting
  bool firstInsert = compass.insert("Brandon", 45679999, 20, {"COP3530", "MAC2311"});
  REQUIRE(firstInsert == true);

  SECTION("Failed Insert: different name, same ID") {
    bool dupInsert = compass.insert("Arandon", 45679999, 20, {"COP3530", "MAC2311"});
    REQUIRE(dupInsert == false);
  };

  SECTION("Successful insert: same name, different ID") {
    bool sucInsert = compass.insert("Brandon", 45679998, 20, {"COP3530", "MAC2311"});;
    REQUIRE(sucInsert == true);
  };

  // each section runs the setup code independently to ensure that they don't
  // affect each other
}

// Test 3: CampusCompass::insert check Class and Student structs
TEST_CASE("CampusCompass::insert check Class and Student structs", "[CampusCompass][insert]") {
  // Object initialization
  CampusCompass compass;
  std::string edgesPath = "./data/edges.csv";
  std::string classesPath = "./data/classes.csv";
  compass.ParseCSV(edgesPath, classesPath);
  
  // Inserting
  compass.insert("Brandon", 45679999, 20, {"COP3530", "MAC2311"});
  compass.insert("Brian", 35459999, 21, {"COP3530", "CDA3101", "MAC2311"});
  compass.insert("Briana", 87879999, 22, {"CDA3101", "MAC2311", "EEL3701"});

  // Validation
  unordered_set<int> outEnrolledStudentID = compass.getEnrolledStudentID("COP3530");
  // Condition 1: 45679999 found
  REQUIRE(outEnrolledStudentID.find(45679999) != outEnrolledStudentID.end());
  // Condition 2: 35459999 found
  REQUIRE(outEnrolledStudentID.find(35459999) != outEnrolledStudentID.end());
  // Condition 3: 87879999 not found
  REQUIRE(outEnrolledStudentID.find(87879999) == outEnrolledStudentID.end());
  // Condition 4: obj students[id] should have its enrolled class attribute updated
  set<string> outEnrolledClassCode = compass.getEnrolledClassCode(87879999);
  set<string> expectedEnrolledClassCode = {"CDA3101", "MAC2311", "EEL3701"};
  REQUIRE(outEnrolledClassCode == expectedEnrolledClassCode);

  // Check EnrolledClassCode sorted in lexographical order
  compass.insert("Briana", 10000001, 22, {"COP3503", "EEL3701", "COP3502"});
  set<string> outSortedClassCode = compass.getEnrolledClassCode(10000001);
  set<string> expectedSortedClassCode = {"COP3502", "COP3503", "EEL3701"};
  REQUIRE(outSortedClassCode == expectedSortedClassCode);
  vector<string> expectedUnsortedClassCode = {"COP3503", "EEL3701", "COP3502"};
  int i = 0;
  for (const auto& code : outSortedClassCode) {
    REQUIRE(code != expectedUnsortedClassCode[i]);
    i++;
  }
}

// Test 4: CampusCompass::remove check Class and Student structs
TEST_CASE("CampusCompass::remove check Class and Student structs", "[CampusCompass][remove]") {
  // Object initialization
  CampusCompass compass;
  std::string edgesPath = "./data/edges.csv";
  std::string classesPath = "./data/classes.csv";
  compass.ParseCSV(edgesPath, classesPath);
  
  // Inserting
  compass.insert("Brandon", 45679999, 20, {"COP3530", "MAC2311"});
  compass.insert("Brian", 35459999, 21, {"COP3530", "CDA3101", "MAC2311"});
  compass.insert("Briana", 87879999, 22, {"CDA3101", "MAC2311", "EEL3701"});

  // Valid removal
  bool remove = compass.remove(45679999);
  REQUIRE(remove == true);
  // Invalid removal
  bool invalidRemove = compass.remove(10000001); //does not exist
  REQUIRE(invalidRemove == false);

  // Validation
  unordered_set<int> outEnrolledStudentID = compass.getEnrolledStudentID("COP3530");
  // Condition 1: 45679999 not found/removed
  REQUIRE(outEnrolledStudentID.find(45679999) == outEnrolledStudentID.end());
  // Condition 2: 35459999 found
  REQUIRE(outEnrolledStudentID.find(35459999) != outEnrolledStudentID.end());
}

// Test 5: CampusCompass::dropClass check Class and Student structs
TEST_CASE("CampusCompass::dropClass check Class and Student structs", "[CampusCompass][remove]") {
  // Object initialization
  CampusCompass compass;
  std::string edgesPath = "./data/edges.csv";
  std::string classesPath = "./data/classes.csv";
  compass.ParseCSV(edgesPath, classesPath);
  
  // Inserting
  compass.insert("Brandon", 45679999, 20, {"COP3530", "MAC2311"});
  compass.insert("Brian", 35459999, 21, {"COP3530", "CDA3101", "MAC2311"});
  compass.insert("Briana", 87879999, 22, {"CDA3101", "MAC2311", "EEL3701"});

  // Valid removal
  bool drop = compass.dropClass(45679999, "COP3530");
  REQUIRE(drop == true);
  // Invalid removal
  bool invalidDrop = compass.dropClass(45679999, "COP3530"); //does not exist
  REQUIRE(invalidDrop == false);

  // Validation
  unordered_set<int> outEnrolledStudentID = compass.getEnrolledStudentID("COP3530");
  // Condition 1: 45679999 not found/removed
  REQUIRE(outEnrolledStudentID.find(45679999) == outEnrolledStudentID.end());
  // Condition 2: 35459999 found
  REQUIRE(outEnrolledStudentID.find(35459999) != outEnrolledStudentID.end());
  // Condition 3: removed from student's enrolledClasses
  set<std::string> outEnrolledClasses = compass.getEnrolledClassCode(45679999);
  set<std::string> expectedEnrolledClasses = {"MAC2311"};
  REQUIRE(outEnrolledClasses == expectedEnrolledClasses);
}

// Test 6: CampusCompass::replaceClass check Class and Student structs
TEST_CASE("CampusCompass::replaceClass check Class and Student structs", "[CampusCompass][replaceClass]") {
  // Object initialization
  CampusCompass compass;
  std::string edgesPath = "./data/edges.csv";
  std::string classesPath = "./data/classes.csv";
  compass.ParseCSV(edgesPath, classesPath);
  
  // Inserting
  compass.insert("Brandon", 45679999, 20, {"COP3530", "MAC2311"});
  compass.insert("Brian", 35459999, 21, {"COP3530", "CDA3101", "MAC2311"});
  compass.insert("Briana", 87879999, 22, {"CDA3101", "MAC2311", "EEL3701"});

  // Valid replace COP3530 -> CDA3101 = {CDA3101, MAC2311}
  bool replace = compass.replaceClass(45679999, "COP3530", "CDA3101");
  REQUIRE(replace == true);
  // Invalid replace
  SECTION("Failed replace: from non-existent course") {
    bool invalidReplace = compass.replaceClass(45679999, "COP3530", "EEL3701"); //does not exist
    REQUIRE(invalidReplace == false);
  };
  SECTION("Failed replace: to already existing course") {
    bool invalidReplace = compass.replaceClass(45679999, "CDA3101", "MAC2311"); //does not exist
    REQUIRE(invalidReplace == false);
  };
  

  // Validation
  unordered_set<int> outEnrolledStudentID = compass.getEnrolledStudentID("COP3530");
  // Condition 1: 45679999 not found/removed from "COP3530"
  REQUIRE(outEnrolledStudentID.find(45679999) == outEnrolledStudentID.end());
  // Condition 2: 35459999 found
  REQUIRE(outEnrolledStudentID.find(35459999) != outEnrolledStudentID.end());
  // Condition 3: 45679999 enrolled to CDA3101
  unordered_set<int> outEnrolledStudentID1 = compass.getEnrolledStudentID("CDA3101");
  REQUIRE(outEnrolledStudentID1.find(45679999) != outEnrolledStudentID1.end());
  // Condition 4: replaced from student's enrolledClasses
  set<std::string> outEnrolledClasses = compass.getEnrolledClassCode(45679999);
  set<std::string> expectedEnrolledClasses = {"CDA3101", "MAC2311"};
  REQUIRE(outEnrolledClasses == expectedEnrolledClasses);
}

// Test 7: CampusCompass::removeClass check Class and Student structs
TEST_CASE("CampusCompass::removeClass check Class and Student structs", "[CampusCompass][removeClass]") {
  // Object initialization
  CampusCompass compass;
  std::string edgesPath = "./data/edges.csv";
  std::string classesPath = "./data/classes.csv";
  compass.ParseCSV(edgesPath, classesPath);
  
  // Inserting
  compass.insert("Brandon", 45679999, 20, {"COP3530", "MAC2311"});
  compass.insert("Brian", 35459999, 21, {"COP3530", "CDA3101", "MAC2311"});
  compass.insert("Briana", 87879999, 22, {"CDA3101", "MAC2311", "EEL3701"});

  // Valid removal
  bool remove = compass.removeClass("COP3530");
  REQUIRE(remove == true);
  // Invalid removal
  bool invalidRemove = compass.removeClass("COP3530"); //does not exist
  REQUIRE(invalidRemove == false);

  // Validation
  set<std::string> outEnrolledClassCode = compass.getEnrolledClassCode(45679999);
  // Condition 1: COP3530 not found/removed
  REQUIRE(outEnrolledClassCode.find("COP3530") == outEnrolledClassCode.end());
  // Condition 2: MAC2311 found
  REQUIRE(outEnrolledClassCode.find("MAC2311") != outEnrolledClassCode.end());
  // Condition 3: removed from student's enrolledClasses
  set<std::string> outEnrolledClasses = compass.getEnrolledClassCode(45679999);
  set<std::string> expectedEnrolledClasses = {"MAC2311"};
  REQUIRE(outEnrolledClasses == expectedEnrolledClasses);
}

// Test 8: CampusCompass::toggleEdgesClosure checkEdgeStatus and isConnected
TEST_CASE("CampusCompass::toggleEdgesClosure checkEdgeStatus and isConnected", "[CampusCompass][toggleEdgesClosure]") {
  // Object initialization
  CampusCompass compass;
  std::string edgesPath = "./data/edges.csv";
  std::string classesPath = "./data/classes.csv";
  compass.ParseCSV(edgesPath, classesPath);
  
  // Inserting
  compass.insert("Brandon", 45679999, 20, {"COP3530", "MAC2311"});
  compass.insert("Brian", 35459999, 21, {"COP3530", "CDA3101", "MAC2311"});
  compass.insert("Briana", 87879999, 22, {"CDA3101", "MAC2311", "EEL3701"});

  // Validation
  bool toggle;
  // LocID_1 = 1; LocID_2 = 2; Weight = 3; Connected
  REQUIRE(compass.isConnected(1, 2) == true);
  REQUIRE(compass.isConnected(2, 1) == true);
  REQUIRE(compass.getWeight(1, 2) == 3);
  REQUIRE(compass.getWeight(2, 1) == 3);
  // edge status = open
  REQUIRE(compass.checkEdgeStatus(1, 2) == "open");
  REQUIRE(compass.checkEdgeStatus(2, 1) == "open");
  // toggle to close
  toggle = compass.toggleEdgesClosure(1, 2);
  REQUIRE(toggle == true);
  REQUIRE(compass.checkEdgeStatus(1, 2) == "closed");
  REQUIRE(compass.checkEdgeStatus(2, 1) == "closed");
  // toggle to open
  compass.toggleEdgesClosure(2, 1);
  REQUIRE(compass.checkEdgeStatus(1, 2) == "open");
  REQUIRE(compass.checkEdgeStatus(2, 1) == "open");

  // LocID_1 = 1; LocID_2 = 3; Weight = -1; DNE
  REQUIRE(compass.isConnected(1, 3) == false);
  REQUIRE(compass.isConnected(3, 1) == false);
  REQUIRE(compass.getWeight(1, 3) == -1);
  REQUIRE(compass.checkEdgeStatus(1, 3) == "DNE");
  REQUIRE(compass.checkEdgeStatus(3, 1) == "DNE");
}

// Test 9: CampusCompass::shortestTimes
TEST_CASE("CampusCompass::shortestTimes", "[CampusCompass][shortestTimes]") {
  // Object initialization
  CampusCompass compass;
  std::string edgesPath = "./data/edges.csv";
  std::string classesPath = "./data/classes.csv";
  compass.ParseCSV(edgesPath, classesPath);
  
  // Inserting
  compass.insert("Brandon", 45679999, 20, {"COP3530", "MAC2311"});
  compass.insert("Brian", 35459999, 21, {"COP3530", "CDA3101", "MAC2311"});
  compass.insert("Briana", 87879999, 22, {"CDA3101", "MAC2311", "EEL3701"});

  // Validation
  auto dist = compass.shortestTimes(1);
  REQUIRE(dist[4] == 2);   // direct
  REQUIRE(dist[2] == 3);   // direct

}

// Test 9: CampusCompass::shortestTimes
TEST_CASE("CampusCompass::shortestTimes", "[CampusCompass][shortestTimes]") {
  // Object initialization
  CampusCompass compass;
  std::string edgesPath = "./data/edges.csv";
  std::string classesPath = "./data/classes.csv";
  compass.ParseCSV(edgesPath, classesPath);
  
  // Inserting
  compass.insert("Brandon", 45679999, 20, {"COP3530", "MAC2311"});
  compass.insert("Brian", 35459999, 21, {"COP3530", "CDA3101", "MAC2311"});
  compass.insert("Briana", 87879999, 22, {"CDA3101", "MAC2311", "EEL3701"});

  // Validation
  

}

// Refer to Canvas for a list of required tests. 
// We encourage you to write more than required to ensure proper functionality, but only the ones on Canvas will be graded.

// See the following for an example of how to easily test your output.
// Note that while this works, I recommend also creating plenty of unit tests for particular functions within your code.
// This pattern should only be used for final, end-to-end testing.

// This uses C++ "raw strings" and assumes your CampusCompass outputs a string with
//   the same thing you print.
// TEST_CASE("Example CampusCompass Output Test", "[flag]") {
//   // the following is a "raw string" - you can write the exact input (without
//   //   any indentation!) and it should work as expected
//   // this is based on the input and output of the first public test case
//   string input = R"(6
// insert "Student A" 10000001 1 1 COP3502
// insert "Student B" 10000002 1 1 COP3502
// insert "Student C" 10000003 1 2 COP3502 MAC2311
// dropClass 10000001 COP3502
// remove 10000001
// removeClass COP3502
// )";

//   string expectedOutput = R"(successful
// successful
// successful
// successful
// unsuccessful
// 2
// )";

//   string actualOutput;

//   // somehow pass your input into your CampusCompass and parse it to call the
//   // correct functions, for example:
//   /*
//   CampusCompass c;
//   c.parseInput(input)
//   // this would be some function that sends the output from your class into a string for use in testing
//   actualOutput = c.getStringRepresentation()
//   */

//   REQUIRE(actualOutput == expectedOutput);
// }
