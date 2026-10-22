#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

struct Course {
    string number;
    string title;
    vector<string> prerequisites;
};

string trim(const string& value) {
    const size_t first = value.find_first_not_of(" \t\r\n");
    if (first == string::npos) return "";
    const size_t last = value.find_last_not_of(" \t\r\n");
    return value.substr(first, last - first + 1);
}

string upper(string value) {
    transform(value.begin(), value.end(), value.begin(),
              [](unsigned char ch) { return static_cast<char>(toupper(ch)); });
    return value;
}

// An ordered map stores course objects by number and maintains ascending key order.
using CourseCatalog = map<string, Course>;

bool loadCourses(const string& filename, CourseCatalog& catalog) {
    ifstream file(filename);
    if (!file) {
        cout << "Error: Could not open file '" << filename << "'.\n";
        return false;
    }

    CourseCatalog loaded;
    string line;
    size_t lineNumber = 0;
    while (getline(file, line)) {
        ++lineNumber;
        if (trim(line).empty()) continue;

        stringstream stream(line);
        vector<string> fields;
        string field;
        while (getline(stream, field, ',')) fields.push_back(trim(field));
        if (!line.empty() && line.back() == ',') fields.push_back("");

        if (fields.size() < 2 || fields[0].empty() || fields[1].empty()) {
            cout << "Error: Invalid course data on line " << lineNumber << ".\n";
            return false;
        }

        Course course;
        course.number = upper(fields[0]);
        course.title = fields[1];
        for (size_t i = 2; i < fields.size(); ++i) {
            if (!fields[i].empty()) course.prerequisites.push_back(upper(fields[i]));
        }
        if (!loaded.emplace(course.number, course).second) {
            cout << "Error: Duplicate course " << course.number << " on line " << lineNumber << ".\n";
            return false;
        }
    }

    if (file.bad() || loaded.empty()) {
        cout << "Error: File could not be read or contains no courses.\n";
        return false;
    }

    // Check references only after every course has been read.
    for (const auto& entry : loaded) {
        for (const string& prerequisite : entry.second.prerequisites) {
            if (loaded.find(prerequisite) == loaded.end()) {
                cout << "Error: Unknown prerequisite " << prerequisite
                     << " for " << entry.first << ".\n";
                return false;
            }
        }
    }

    catalog.swap(loaded); // A failed load does not replace previously valid data.
    cout << "Successfully loaded " << catalog.size() << " courses.\n";
    return true;
}

void printCourseList(const CourseCatalog& catalog) {
    cout << "Here is a sample schedule:\n\n";
    for (const auto& entry : catalog) {
        cout << entry.second.number << ", " << entry.second.title << '\n';
    }
}

void printCourse(const CourseCatalog& catalog, const string& input) {
    const string number = upper(trim(input));
    const auto found = catalog.find(number);
    if (found == catalog.end()) {
        cout << "Error: Course " << number << " was not found.\n";
        return;
    }

    const Course& course = found->second;
    cout << course.number << ", " << course.title << '\n';
    cout << "Prerequisites: ";
    if (course.prerequisites.empty()) {
        cout << "None\n";
        return;
    }
    for (size_t i = 0; i < course.prerequisites.size(); ++i) {
        if (i > 0) cout << ", ";
        const string& prerequisite = course.prerequisites[i];
        cout << prerequisite << " (" << catalog.at(prerequisite).title << ")";
    }
    cout << '\n';
}

void printMenu() {
    cout << "\n    1. Load Data Structure.\n"
         << "    2. Print Course List.\n"
         << "    3. Print Course.\n"
         << "    9. Exit\n\n"
         << "What would you like to do? ";
}

int main() {
    CourseCatalog catalog;
    cout << "Welcome to the course planner.\n";
    string choice;
    while (true) {
        printMenu();
        if (!getline(cin, choice)) break;
        choice = trim(choice);

        if (choice == "9") {
            cout << "Thank you for using the course planner!\n";
            break;
        }
        if (choice == "1") {
            cout << "Enter the course data file name: ";
            string filename;
            if (!getline(cin, filename)) break;
            if (trim(filename).empty()) {
                cout << "Error: File name cannot be empty.\n";
            } else {
                loadCourses(trim(filename), catalog);
            }
        } else if (choice == "2") {
            if (catalog.empty()) cout << "Please load course data first (option 1).\n";
            else printCourseList(catalog);
        } else if (choice == "3") {
            if (catalog.empty()) {
                cout << "Please load course data first (option 1).\n";
            } else {
                cout << "What course do you want to know about? ";
                string number;
                if (!getline(cin, number)) break;
                printCourse(catalog, number);
            }
        } else {
            cout << (choice.empty() ? "Empty input" : choice)
                 << " is not a valid option.\n";
        }
    }
    return 0;
}
