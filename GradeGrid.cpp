#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <limits>

using namespace std;

struct AridNumber {
    int year = 0;
    int rollNumber = 0;
};
struct Student {
    string name;
    AridNumber regNumber;
    string courseCode;
    string semester;
    int marks = 0;
    int totalMarks = 100;
    double gpa = 0.0;
    string grade = "N/A";
    Student* next = NULL;
};
struct Teacher {
    int teacherId = 0;
    string fullName;
    string username;
    string password;
    string department;
    string designation = "Lecturer";
    Teacher* next = NULL;
};

Student* Students = NULL;
Teacher* Teachers = NULL;

bool isValidTeacher(string username, string password);
bool isValidStudent(int year, int rollNumber);
Student* getStudentRecord(int year, int rollNumber);
void addNewStudent();
void addNewTeacher();
void loadStudents();
void loadTeachers();
void saveStudents();
void saveTeachers();
void deleteAllRecords();
void launchTeacherPortal();
void launchStudentPortal();
void launchAdminPortal();
void printAllStudents();
void printAllTeachers();

int main() {
    cout << "========================================================" << endl;
    cout << "-> GradeGrid: An Application to track Student records <-" << endl;
    cout << "========================================================" << endl;

    loadStudents();
    loadTeachers();

    short int n;
    char choice;
    do {
        cout << "Login as\n1.Teacher\n2.Student\n3.Admin\n";
        cin >> n;
        switch (n) {
            case 1:
                launchTeacherPortal();
                break;
            case 2:
                launchStudentPortal();
                break;
            case 3:
                launchAdminPortal();
                break;
            default:
                cout << "Invalid Choice! Try again";
        }
        cout << "Want to return to Main Menu? (y/n)";
        cin >> choice;
    } while (choice == 'y' || choice == 'Y');

    saveStudents();
    saveTeachers();
    deleteAllRecords();
    return 0;
}

void addNewStudent() {
    Student* newStudent = new Student;
    cout << "Adding Student Record, Please Enter the following details" << endl;
    cout << "Enter Student Name:";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, newStudent->name);
    cout << "Enter Batch Year:";
    cin >> newStudent->regNumber.year;
    cout << "Enter Roll Number:";
    cin >> newStudent->regNumber.rollNumber;
    cout << "Enter Course Code:";
    cin >> newStudent->courseCode;
    cout << "Enter Semester:";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, newStudent->semester);
    cout << "Enter marks:";
    cin >> newStudent->marks;
    cout << "Enter Total Marks:";
    cin >> newStudent->totalMarks;
    cout << "Enter GPA:";
    cin >> newStudent->gpa;
    cout << "Enter Grade:";
    cin >> newStudent->grade;
    newStudent->next = NULL;

    if (Students == NULL) {
        Students = newStudent;
        return;
    }
    Student* ptr = Students;
    while (ptr->next != NULL) {
        ptr = ptr->next;
    }
    ptr->next = newStudent;
}
void addNewTeacher() {
    Teacher* newTeacher = new Teacher;
    cout << "Enter Teacher ID: ";
    cin >> newTeacher->teacherId;
    cout << "Enter Full Name: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, newTeacher->fullName);
    cout << "Enter Username: ";
    cin >> newTeacher->username;
    cout << "Enter password: ";
    cin >> newTeacher->password;
    cout << "Enter Department: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, newTeacher->department);
    cout << "Enter Designation: ";
    getline(cin, newTeacher->designation);
    newTeacher->next = NULL;

    if (Teachers == NULL) {
        Teachers = newTeacher;
        return;
    }
    Teacher* ptr = Teachers;
    while (ptr->next != NULL) {
        ptr = ptr->next;
    }
    ptr->next = newTeacher;
}
void loadStudents() {
    ifstream file("studentrecords.tsv");
    if (!file) return;

    string line, cell;
    while (getline(file, line)) {
        stringstream ss(line);
        Student* s = new Student;

        getline(ss, s->name, '\t');
        getline(ss, cell, '\t'); s->regNumber.year = stoi(cell);
        getline(ss, cell, '\t'); s->regNumber.rollNumber = stoi(cell);
        getline(ss, s->courseCode, '\t');
        getline(ss, s->semester, '\t');
        getline(ss, cell, '\t'); s->marks = stoi(cell);
        getline(ss, cell, '\t'); s->totalMarks = stoi(cell);
        getline(ss, cell, '\t'); s->gpa = stod(cell);
        getline(ss, s->grade, '\t');
        s->next = NULL;

        if (Students == NULL) {
            Students = s;
        } else {
            Student* ptr = Students;
            while (ptr->next != NULL) ptr = ptr->next;
            ptr->next = s;
        }
    }
}
void loadTeachers() {
    ifstream file("teacherRecords.tsv");
    if (!file) return;

    string line, cell;
    while (getline(file, line)) {
        stringstream ss(line);
        Teacher* t = new Teacher;

        getline(ss, cell, '\t'); t->teacherId = stoi(cell);
        getline(ss, t->fullName, '\t');
        getline(ss, t->username, '\t');
        getline(ss, t->password, '\t');
        getline(ss, t->department, '\t');
        getline(ss, t->designation, '\t');
        t->next = NULL;

        if (Teachers == NULL) {
            Teachers = t;
        } else {
            Teacher* ptr = Teachers;
            while (ptr->next != NULL) ptr = ptr->next;
            ptr->next = t;
        }
    }
}
void saveStudents() {
    ofstream file("studentrecords.tsv");
    if (!file) return;

    Student* ptr = Students;
    while (ptr != NULL) {
        file << ptr->name << '\t'
             << ptr->regNumber.year << '\t'
             << ptr->regNumber.rollNumber << '\t'
             << ptr->courseCode << '\t'
             << ptr->semester << '\t'
             << ptr->marks << '\t'
             << ptr->totalMarks << '\t'
             << ptr->gpa << '\t'
             << ptr->grade << '\n';
        ptr = ptr->next;
    }
}
void saveTeachers() {
    ofstream file("teacherRecords.tsv");
    if (!file) return;

    Teacher* ptr = Teachers;
    while (ptr != NULL) {
        file << ptr->teacherId << '\t'
             << ptr->fullName << '\t'
             << ptr->username << '\t'
             << ptr->password << '\t'
             << ptr->department << '\t'
             << ptr->designation << '\n';
        ptr = ptr->next;
    }
}
bool isValidTeacher(string username, string password) {
    Teacher* ptr = Teachers;
    while (ptr != NULL) {
        if (ptr->username == username && ptr->password == password)
            return true;
        ptr = ptr->next;
    }
    return false;
}
bool isValidStudent(int year, int rollNumber) {
    Student* ptr = Students;
    while (ptr != NULL) {
        if (ptr->regNumber.year == year && ptr->regNumber.rollNumber == rollNumber)
            return true;
        ptr = ptr->next;
    }
    return false;
}
Student* getStudentRecord(int year, int rollNumber) {
    Student* ptr = Students;
    while (ptr != NULL) {
        if (ptr->regNumber.year == year && ptr->regNumber.rollNumber == rollNumber) {
            break;
        }
        ptr = ptr->next;
    }
    return ptr;
}
void deleteAllRecords() {
    Student* ptr1 = Students;
    while (ptr1 != NULL) {
        Student* temp = ptr1->next;
        delete ptr1;
        ptr1 = temp;
    }
    Teacher* ptr2 = Teachers;
    while (ptr2 != NULL) {
        Teacher* temp2 = ptr2->next;
        delete ptr2;
        ptr2 = temp2;
    }
}
void launchTeacherPortal() {
    string username;
    string password;
    cout << "Enter Username:";
    cin >> username;
    cout << "Enter Password: ";
    cin >> password;
    if (isValidTeacher(username, password)) {
        cout << "<------------Teacher Portal--------------->";
        while (true) {
            cout << "Choose among the following options:" << endl;
            cout << "1.See all Student Records\n2.Update Student record\n3.Add new Student\n4.Exit\n";
            short int choice;
            cin >> choice;
            switch (choice) {
                case 1:
                    printAllStudents();
                    break;
                case 2: {
                    int year;
                    int rollNumber;
                    int choice;
                    cout << "Enter year:";
                    cin >> year;
                    cout << "Enter rollNumber";
                    cin >> rollNumber;
                    if (!isValidStudent(year, rollNumber)) {
                        cout << "Invalid Arid Number!\n";
                        break;
                    }
                    Student* fetchedRecord = getStudentRecord(year, rollNumber);
                    cout << "Choose what you wish to change:\n1.Name\n2.Marks\n3.Grade";
                    cin >> choice;
                    switch (choice) {
                        case 1:
                            cout << "Enter Name:";
                            cin >> fetchedRecord->name;
                            break;
                        case 2:
                            cout << "Enter Marks:";
                            cin >> fetchedRecord->marks;
                            break;
                        case 3:
                            cout << "Enter Grade:";
                            cin >> fetchedRecord->grade;
                            break;
                        default:
                            cout << "Invalid Choice";
                            break;
                    }
                    break;
                }
                case 3:
                    addNewStudent();
                    break;
                case 4:
                    return;
                default:
                    cout << "Invalid Choice try again";
            }
        }
    } else {
        cout << "Invalid Username or password, ask Admin!";
        return;
    }
}
void launchStudentPortal() {
    int year, rollNumber;
    cout << "Enter Batch year: ";
    cin >> year;
    cout << "Enter Roll Number:";
    cin >> rollNumber;
    bool exists = isValidStudent(year, rollNumber);
    if (exists) {
        Student* record = getStudentRecord(year, rollNumber);
        cout << "Your Record:" << endl;
        cout << "=======================================";
        cout << "Your Arid Number:" << record->regNumber.year << "-ARID-" << record->regNumber.rollNumber;
        cout << "Marks:" << record->marks;
        cout << "Grade:" << record->grade;
        cout << "=======================================";
    } else {
        cout << "Could not find Arid Number:" << year << "-ARID-" << rollNumber << endl;
        cout << "Ask Your Teacher to add you";
    }
}
void launchAdminPortal() {
    string password;
    cout << "Enter Password for Admin:";
    cin >> password;

    if (password == "12345") {
        int choice;
        cout << "Admin Access Granted!\n";
        a:cout << "Enter a choice:\n1.Add new Teacher\n2.View Teachers Records\n";
        cin >> choice;
        switch (choice) {
            case 1:
                addNewTeacher();
                break;
            case 2:
                printAllTeachers();
                break;
            default:
                cout << "Invalid Choice!\n";
                goto a;
        }
    } else {
        cout << "Wrong Admin Password!\n";
    }
}
void printAllTeachers() {
    if (Teachers == NULL) {
        cout << "There are no Teachers" << endl;
        return;
    }
    int n = 1;
    Teacher* ptr = Teachers;
    while (ptr != NULL) {
        cout << "Teacher Record " << n << endl;
        cout << "Teacher ID: " << ptr->teacherId << endl;
        cout << "Full Name: " << ptr->fullName << endl;
        cout << "Username: " << ptr->username << endl;
        cout << "Password: " << ptr->password << endl;
        cout << "Department: " << ptr->department << endl;
        cout << "Designation: " << ptr->designation << endl;
        cout << endl;
        n++;
        ptr = ptr->next;
    }
}
void printAllStudents() {
    if (Students == NULL) {
        cout << "There are no Students" << endl;
        return;
    }
    int n = 1;
    Student* ptr = Students;
    cout << "\n<=========Student Records============>" << endl;
    while (ptr != NULL) {
        cout << "Student Record " << n << endl;
        cout << "Name: " << ptr->name << endl;
        cout << "Batch Year: " << ptr->regNumber.year << endl;
        cout << "Roll Number: " << ptr->regNumber.rollNumber << endl;
        cout << "Arid Number: " << ptr->regNumber.year << "-ARID-" << ptr->regNumber.rollNumber << endl;
        cout << "Course Code: " << ptr->courseCode << endl;
        cout << "Semester: " << ptr->semester << endl;
        cout << "Marks: " << ptr->marks << endl;
        cout << "Total Marks: " << ptr->totalMarks << endl;
        cout << "GPA: " << ptr->gpa << endl;
        cout << "Grade: " << ptr->grade << endl;
        cout << endl;
        n++;
        ptr = ptr->next;
    }
}