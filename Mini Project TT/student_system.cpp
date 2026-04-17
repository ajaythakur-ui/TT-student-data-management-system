#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <ctime>
#include <algorithm>
#include <locale>
#include <codecvt>
#include <sstream>  // Add this for stringstream

using namespace std;

// Structure to store date
struct Date {
    int day, month, year;
};

// Structure for student records
struct Student {
    int id;
    string name;
    Date joiningDate;
    int joiningYear;
    float marks[6];      // marks for 6 subjects
    float percentage;
    char grade;
    int passingYear;
    string board;
    string stream;       // Science, Commerce, Arts for higher secondary
};

// Global vector to store all students
vector<Student> students;
const string filename = "students.txt";

// Function prototypes
void displayMenu();
void addStudent();
void viewAllStudents();
void searchStudent();
void updateStudent();
void deleteStudent();
void calculateGrade(Student &s);
void saveToFile();
void loadFromFile();
void displayStudent(const Student &s);
void clearScreen();
void waitForEnter();
void showStatistics();
void generateReport();

// Calculate percentage and grade
void calculateGrade(Student &s) {
    float total = 0;
    for(int i = 0; i < 6; i++) {
        total += s.marks[i];
    }
    s.percentage = (total / 600) * 100;
    
    if(s.percentage >= 90) s.grade = 'A';
    else if(s.percentage >= 80) s.grade = 'B';
    else if(s.percentage >= 70) s.grade = 'C';
    else if(s.percentage >= 60) s.grade = 'D';
    else if(s.percentage >= 50) s.grade = 'E';
    else s.grade = 'F';
}

// Get grade description
string getGradeDescription(char grade) {
    switch(grade) {
        case 'A': return "Excellent";
        case 'B': return "Very Good";
        case 'C': return "Good";
        case 'D': return "Average";
        case 'E': return "Pass";
        case 'F': return "Fail";
        default: return "Unknown";
    }
}

// Save students to file
void saveToFile() {
    ofstream file(filename);
    if(!file.is_open()) {
        cout << "Error saving data!\n";
        return;
    }
    
    for(const auto &s : students) {
        file << s.id << "|"
             << s.name << "|"
             << s.joiningDate.day << "|"
             << s.joiningDate.month << "|"
             << s.joiningDate.year << "|"
             << s.joiningYear << "|";
        
        for(int i = 0; i < 6; i++) {
            file << s.marks[i] << "|";
        }
        
        file << s.percentage << "|"
             << s.grade << "|"
             << s.passingYear << "|"
             << s.board << "|"
             << s.stream << "\n";
    }
    
    file.close();
    cout << "Data saved successfully!\n";
}

// Load students from file
void loadFromFile() {
    ifstream file(filename);
    if(!file.is_open()) {
        return; // No existing file
    }
    
    students.clear();
    string line;
    
    while(getline(file, line)) {
        if(line.empty()) continue;
        
        Student s;
        stringstream ss(line);
        string token;
        
        getline(ss, token, '|'); s.id = stoi(token);
        getline(ss, s.name, '|');
        getline(ss, token, '|'); s.joiningDate.day = stoi(token);
        getline(ss, token, '|'); s.joiningDate.month = stoi(token);
        getline(ss, token, '|'); s.joiningDate.year = stoi(token);
        getline(ss, token, '|'); s.joiningYear = stoi(token);
        
        for(int i = 0; i < 6; i++) {
            getline(ss, token, '|'); s.marks[i] = stof(token);
        }
        
        getline(ss, token, '|'); s.percentage = stof(token);
        getline(ss, token, '|'); s.grade = token[0];
        getline(ss, token, '|'); s.passingYear = stoi(token);
        getline(ss, s.board, '|');
        getline(ss, s.stream);
        
        students.push_back(s);
    }
    
    file.close();
}

// Display a single student
void displayStudent(const Student &s) {
    cout << "\n========================================\n";
    cout << "         STUDENT DETAILS                \n";
    cout << "========================================\n";
    cout << "Student ID     : " << s.id << "\n";
    cout << "Name           : " << s.name << "\n";
    cout << "Joining Date   : " << s.joiningDate.day << "/" 
         << s.joiningDate.month << "/" << s.joiningDate.year << "\n";
    cout << "Joining Year   : " << s.joiningYear << "\n";
    cout << "----------------------------------------\n";
    cout << "         ACADEMIC RECORDS               \n";
    cout << "----------------------------------------\n";
    cout << "Marks (6 subjects):\n";
    for(int i = 0; i < 6; i++) {
        cout << "  Subject " << (i+1) << "        : " << s.marks[i] << "\n";
    }
    cout << "Percentage     : " << fixed << setprecision(2) << s.percentage << "%\n";
    cout << "Grade          : " << s.grade << " (" << getGradeDescription(s.grade) << ")\n";
    cout << "Passing Year   : " << s.passingYear << "\n";
    cout << "Board          : " << s.board << "\n";
    cout << "Stream         : " << s.stream << "\n";
    cout << "========================================\n";
}

// Add new student
void addStudent() {
    Student s;
    
    cout << "\n========================================\n";
    cout << "          ADD NEW STUDENT               \n";
    cout << "========================================\n";
    
    cout << "Enter Student ID: ";
    cin >> s.id;
    
    // Check if ID already exists
    for(const auto &existing : students) {
        if(existing.id == s.id) {
            cout << "\n[ERROR] Student with ID " << s.id << " already exists!\n";
            waitForEnter();
            return;
        }
    }
    
    cin.ignore();
    cout << "Enter Student Name: ";
    getline(cin, s.name);
    
    cout << "\nEnter Joining Date:\n";
    cout << "  Day (1-31): ";
    cin >> s.joiningDate.day;
    cout << "  Month (1-12): ";
    cin >> s.joiningDate.month;
    cout << "  Year: ";
    cin >> s.joiningDate.year;
    
    cout << "Enter Joining Year: ";
    cin >> s.joiningYear;
    
    cout << "\n========================================\n";
    cout << "Enter Marks for 6 Subjects (out of 100):\n";
    for(int i = 0; i < 6; i++) {
        cout << "  Subject " << (i+1) << ": ";
        cin >> s.marks[i];
        // Validate marks
        if(s.marks[i] < 0 || s.marks[i] > 100) {
            cout << "  [WARNING] Invalid marks! Setting to 0.\n";
            s.marks[i] = 0;
        }
    }
    
    cout << "Enter Passing Year: ";
    cin >> s.passingYear;
    
    cin.ignore();
    cout << "Enter Board Name (e.g., CBSE, ICSE): ";
    getline(cin, s.board);
    
    cout << "Enter Stream (Science/Commerce/Arts): ";
    getline(cin, s.stream);
    
    // Calculate percentage and grade
    calculateGrade(s);
    
    students.push_back(s);
    saveToFile();
    
    cout << "\n[SUCCESS] Student added successfully!\n";
    displayStudent(s);
    waitForEnter();
}

// View all students
void viewAllStudents() {
    if(students.empty()) {
        cout << "\n[INFO] No student records found!\n";
        waitForEnter();
        return;
    }
    
    cout << "\n================================================================================\n";
    cout << "                         ALL STUDENT RECORDS                                    \n";
    cout << "================================================================================\n";
    cout << left << setw(10) << "ID" 
         << setw(25) << "Name" 
         << setw(12) << "Percentage" 
         << setw(8) << "Grade" 
         << setw(15) << "Stream" << "\n";
    cout << "--------------------------------------------------------------------------------\n";
    
    for(const auto &s : students) {
        cout << left << setw(10) << s.id
             << setw(25) << s.name.substr(0, 24)
             << setw(12) << fixed << setprecision(2) << s.percentage
             << setw(8) << s.grade
             << setw(15) << s.stream << "\n";
    }
    cout << "================================================================================\n";
    cout << "Total Students: " << students.size() << "\n";
    waitForEnter();
}

// Search student by ID
void searchStudent() {
    if(students.empty()) {
        cout << "\n[INFO] No student records found!\n";
        waitForEnter();
        return;
    }
    
    int id;
    cout << "\nEnter Student ID to search: ";
    cin >> id;
    
    for(const auto &s : students) {
        if(s.id == id) {
            displayStudent(s);
            waitForEnter();
            return;
        }
    }
    
    cout << "\n[ERROR] Student with ID " << id << " not found!\n";
    waitForEnter();
}

// Update student
void updateStudent() {
    if(students.empty()) {
        cout << "\n[INFO] No student records found!\n";
        waitForEnter();
        return;
    }
    
    int id;
    cout << "\nEnter Student ID to update: ";
    cin >> id;
    
    for(auto &s : students) {
        if(s.id == id) {
            cout << "\nCurrent Details:\n";
            displayStudent(s);
            
            cout << "\n========================================\n";
            cout << "           UPDATE STUDENT               \n";
            cout << "========================================\n";
            
            cin.ignore();
            cout << "New Name (current: " << s.name << "): ";
            getline(cin, s.name);
            
            cout << "\nNew Joining Date (current: " << s.joiningDate.day << "/" 
                 << s.joiningDate.month << "/" << s.joiningDate.year << "):\n";
            cout << "  Day: ";
            cin >> s.joiningDate.day;
            cout << "  Month: ";
            cin >> s.joiningDate.month;
            cout << "  Year: ";
            cin >> s.joiningDate.year;
            
            cout << "New Joining Year (current: " << s.joiningYear << "): ";
            cin >> s.joiningYear;
            
            cout << "\nEnter New Marks for 6 Subjects:\n";
            for(int i = 0; i < 6; i++) {
                cout << "  Subject " << (i+1) << " (current: " << s.marks[i] << "): ";
                cin >> s.marks[i];
                if(s.marks[i] < 0 || s.marks[i] > 100) {
                    cout << "  [WARNING] Invalid marks! Keeping previous value.\n";
                }
            }
            
            cout << "New Passing Year (current: " << s.passingYear << "): ";
            cin >> s.passingYear;
            
            cin.ignore();
            cout << "New Board (current: " << s.board << "): ";
            getline(cin, s.board);
            
            cout << "New Stream (current: " << s.stream << "): ";
            getline(cin, s.stream);
            
            // Recalculate grade
            calculateGrade(s);
            
            saveToFile();
            cout << "\n[SUCCESS] Student updated successfully!\n";
            displayStudent(s);
            waitForEnter();
            return;
        }
    }
    
    cout << "\n[ERROR] Student with ID " << id << " not found!\n";
    waitForEnter();
}

// Delete student
void deleteStudent() {
    if(students.empty()) {
        cout << "\n[INFO] No student records found!\n";
        waitForEnter();
        return;
    }
    
    int id;
    cout << "\nEnter Student ID to delete: ";
    cin >> id;
    
    for(auto it = students.begin(); it != students.end(); ++it) {
        if(it->id == id) {
            cout << "\nStudent to delete:\n";
            displayStudent(*it);
            
            char confirm;
            cout << "\n[WARNING] Are you sure you want to delete this student? (y/n): ";
            cin >> confirm;
            
            if(confirm == 'y' || confirm == 'Y') {
                students.erase(it);
                saveToFile();
                cout << "\n[SUCCESS] Student deleted successfully!\n";
            } else {
                cout << "\n[INFO] Deletion cancelled.\n";
            }
            waitForEnter();
            return;
        }
    }
    
    cout << "\n[ERROR] Student with ID " << id << " not found!\n";
    waitForEnter();
}

// Show statistics
void showStatistics() {
    if(students.empty()) {
        cout << "\n[INFO] No student records found!\n";
        waitForEnter();
        return;
    }
    
    float totalPercentage = 0;
    int gradeCount[6] = {0}; // A, B, C, D, E, F
    int totalStudents = students.size();
    
    for(const auto &s : students) {
        totalPercentage += s.percentage;
        
        switch(s.grade) {
            case 'A': gradeCount[0]++; break;
            case 'B': gradeCount[1]++; break;
            case 'C': gradeCount[2]++; break;
            case 'D': gradeCount[3]++; break;
            case 'E': gradeCount[4]++; break;
            case 'F': gradeCount[5]++; break;
        }
    }
    
    float averagePercentage = totalPercentage / totalStudents;
    
    cout << "\n========================================\n";
    cout << "        STATISTICS DASHBOARD            \n";
    cout << "========================================\n";
    cout << "Total Students     : " << totalStudents << "\n";
    cout << "Average Percentage : " << fixed << setprecision(2) << averagePercentage << "%\n";
    cout << "----------------------------------------\n";
    cout << "        GRADE DISTRIBUTION              \n";
    cout << "----------------------------------------\n";
    cout << "A (Excellent)      : " << gradeCount[0] << " students\n";
    cout << "B (Very Good)      : " << gradeCount[1] << " students\n";
    cout << "C (Good)           : " << gradeCount[2] << " students\n";
    cout << "D (Average)        : " << gradeCount[3] << " students\n";
    cout << "E (Pass)           : " << gradeCount[4] << " students\n";
    cout << "F (Fail)           : " << gradeCount[5] << " students\n";
    cout << "========================================\n";
    
    waitForEnter();
}

// Generate report
void generateReport() {
    if(students.empty()) {
        cout << "\n[INFO] No student records to generate report!\n";
        waitForEnter();
        return;
    }
    
    string reportFile = "report_" + to_string(time(nullptr)) + ".txt";
    ofstream report(reportFile);
    
    if(!report.is_open()) {
        cout << "\n[ERROR] Error creating report!\n";
        waitForEnter();
        return;
    }
    
    report << "========================================\n";
    report << "      STUDENT ACADEMIC REPORT          \n";
    report << "========================================\n\n";
    
    for(const auto &s : students) {
        report << "Student ID: " << s.id << "\n";
        report << "Name: " << s.name << "\n";
        report << "Joining Date: " << s.joiningDate.day << "/" 
               << s.joiningDate.month << "/" << s.joiningDate.year << "\n";
        report << "Joining Year: " << s.joiningYear << "\n";
        report << "\nMarks:\n";
        for(int i = 0; i < 6; i++) {
            report << "  Subject " << (i+1) << ": " << s.marks[i] << "\n";
        }
        report << "Percentage: " << fixed << setprecision(2) << s.percentage << "%\n";
        report << "Grade: " << s.grade << " (" << getGradeDescription(s.grade) << ")\n";
        report << "Passing Year: " << s.passingYear << "\n";
        report << "Board: " << s.board << "\n";
        report << "Stream: " << s.stream << "\n";
        report << "\n----------------------------------------\n\n";
    }
    
    report.close();
    cout << "\n[SUCCESS] Report generated successfully: " << reportFile << "\n";
    waitForEnter();
}

// Clear screen based on OS
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// Wait for user to press enter
void waitForEnter() {
    cout << "\nPress Enter to continue...";
    cin.ignore();
    cin.get();
}

// Display main menu
void displayMenu() {
    cout << "\n========================================\n";
    cout << "   STUDENT RECORD MANAGEMENT SYSTEM     \n";
    cout << "========================================\n";
    cout << "  1. Add New Student                    \n";
    cout << "  2. View All Students                  \n";
    cout << "  3. Search Student                     \n";
    cout << "  4. Update Student                     \n";
    cout << "  5. Delete Student                     \n";
    cout << "  6. View Statistics                    \n";
    cout << "  7. Generate Report                    \n";
    cout << "  8. Exit                               \n";
    cout << "========================================\n";
    cout << "Enter your choice (1-8): ";
}

// Main function
int main() {
    // Add the setlocale call here, inside main()
    setlocale(LC_ALL, "");
    
    // Load existing data
    loadFromFile();
    
    int choice;
    
    cout << "\n========================================\n";
    cout << "   WELCOME TO STUDENT RECORD SYSTEM     \n";
    cout << "========================================\n";
    
    do {
        displayMenu();
        cin >> choice;
        
        switch(choice) {
            case 1:
                clearScreen();
                addStudent();
                break;
            case 2:
                clearScreen();
                viewAllStudents();
                break;
            case 3:
                clearScreen();
                searchStudent();
                break;
            case 4:
                clearScreen();
                updateStudent();
                break;
            case 5:
                clearScreen();
                deleteStudent();
                break;
            case 6:
                clearScreen();
                showStatistics();
                break;
            case 7:
                clearScreen();
                generateReport();
                break;
            case 8:
                cout << "\n[Saving] Saving data and exiting...\n";
                saveToFile();
                cout << "\n[Goodbye] Thank you for using the system!\n";
                break;
            default:
                cout << "\n[ERROR] Invalid choice! Please enter 1-8.\n";
                waitForEnter();
        }
        
        if(choice != 8) {
            clearScreen();
        }
        
    } while(choice != 8);
    
    return 0;
}