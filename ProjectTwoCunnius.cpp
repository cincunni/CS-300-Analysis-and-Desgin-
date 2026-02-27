#include <iostream>
#include <fstream>
#include <sstream>
#include <map>
#include <vector>
#include <algorithm>
#include <queue>

using namespace std;

// Course structure
struct Course {
    string courseId;
    string courseName;
    vector<string> prerequisites;
};

// Function declarations
void loadCourses(map<string, Course>& courseMap);
void printAllCourses(const map<string, Course>& courseMap);
void printCourse(const map<string, Course>& courseMap);
void topologicalSort(const map<string, Course>& courseMap);

string toUpperCase(string str) {
    transform(str.begin(), str.end(), str.begin(), ::toupper);
    return str;
}

int main() {
    map<string, Course> courseMap;
    int choice = 0;

    cout << "Welcome to the course planner." << endl;

    while (choice != 9) {

        cout << "1. Load Data Structure." << endl;
        cout << "2. Print Course List." << endl;
        cout << "3. Print Course." << endl;
        cout << "4. Print Courses in Prerequisite Order." << endl;
        cout << "9. Exit" << endl;
        cout << "What would you like to do? ";

        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            choice = -1;
        }

        switch (choice) {

        case 1:
            loadCourses(courseMap);
            break;

        case 2:
            if (courseMap.empty()) {
                cout << "Please load data first." << endl;
            }
            else {
                printAllCourses(courseMap);
            }
            break;

        case 3:
            if (courseMap.empty()) {
                cout << "Please load data first." << endl;
            }
            else {
                printCourse(courseMap);
            }
            break;
        case 4:
            if (courseMap.empty()) {
                cout << "Please load data first." << endl;
            }
            else {
                topologicalSort(courseMap);
            }
            break;
        case 9:
            cout << "Thank you for using the course planner!" << endl;
            break;

        default:
            cout << choice << " is not a valid option." << endl;
        }
    }

    return 0;
}

void loadCourses(map<string, Course>& courseMap) {
    courseMap.clear();

    string fileName;
    cout << "Enter file name: ";
    cin >> fileName;

    ifstream file(fileName);

    if (!file.is_open()) {
        cout << "Error opening file." << endl;
        return;
    }

    string line;

    while (getline(file, line)) {
        stringstream ss(line);
        string token;

        Course course;

        getline(ss, token, ',');
        course.courseId = toUpperCase(token);

        getline(ss, token, ',');
        course.courseName = token;

        while (getline(ss, token, ',')) {
            token.erase(token.begin(), find_if(token.begin(), token.end(), [](int ch) {
                return !isspace(ch);
                }));
            token.erase(find_if(token.rbegin(), token.rend(), [](int ch) {
                return !isspace(ch);
                }).base(), token.end());

            if (!token.empty()) {
                course.prerequisites.push_back(toUpperCase(token));
            }
        }
        courseMap[course.courseId] = course;
    }

    file.close();
    cout << "Courses loaded successfully." << endl;
}

void printAllCourses(const map<string, Course>& courseMap) {

    cout << "Here is a sample schedule:" << endl;

    for (const auto& pair : courseMap) {
        cout << pair.second.courseId << ", "
            << pair.second.courseName << endl;
    }
}

void printCourse(const map<string, Course>& courseMap) {

    string courseId;
    cout << "What course do you want to know about? ";
    cin >> courseId;
    courseId = toUpperCase(courseId);

    auto it = courseMap.find(courseId);

    if (it == courseMap.end()) {
        cout << "Course not found." << endl;
        return;
    }

    cout << it->second.courseId << ", "
        << it->second.courseName << endl;

    if (!it->second.prerequisites.empty()) {

        cout << "Prerequisites: ";
        for (size_t i = 0; i < it->second.prerequisites.size(); ++i) {
            cout << it->second.prerequisites[i];
            if (i < it->second.prerequisites.size() - 1)
                cout << ", ";
        }
        cout << endl;
    }
    else {
        cout << "Prerequisites: None" << endl;
    }
}

void topologicalSort(const map<string, Course>& courseMap) {

    map<string, int> inDegree;
    map<string, vector<string>> adjacencyList;

    for (const auto& pair : courseMap) {
        inDegree[pair.first] = 0;
    }

    for (const auto& pair : courseMap) {
        for (const string& prereq : pair.second.prerequisites) {
            adjacencyList[prereq].push_back(pair.first);
            inDegree[pair.first]++;
        }
    }

    queue<string> q;

    for (const auto& pair : inDegree) {
        if (pair.second == 0) {
            q.push(pair.first);
        }
    }

    vector<string> order;

    while (!q.empty()) {
        string current = q.front();
        q.pop();
        order.push_back(current);

        for (const string& neighbor : adjacencyList[current]) {
            inDegree[neighbor]--;
            if (inDegree[neighbor] == 0) {
                q.push(neighbor);
            }
        }
    }

    if (order.size() != courseMap.size()) {
        cout << "Error: Cycle detected in prerequisites." << endl;
        return;
    }

    cout << "\nCourse Order (Topological Sort):\n" << endl;

    for (const string& courseId : order) {
        cout << courseId << ", "
            << courseMap.at(courseId).courseName << endl;
    }
}