#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <limits>

using namespace std;

struct AridNumber
{
    int year;
    int rollNumber;
};
struct Student
{
    string name;
    AridNumber regNumber;
    int marks;
    string grade;
    Student *next;
};
struct Teacher
{
    string username;
    string password;
    Teacher *next;
};

Student *Students = NULL;
Teacher *Teachers = NULL;

bool isValidTeacher(string username, string password);
bool isValidStudent(int year, int rollNumber);
Student *getStudentRecord(int year, int rollNumber);
void printAllStudents();
void addNewStudent(Student *newStudent);
void addNewTeacher(Teacher *newTeacher);
void deleteAllRecords();
void launchTeacherPortal();
void launchStudentPortal();
void launchAdminPortal();
int loadStudentsFromCSV();
int loadTeachersFromCSV();
void printAllTeachers();

int main()
{
    loadStudentsFromCSV();
    loadTeachersFromCSV();
    ofstream studentRecordInFile("studentRecord.csv");
    if (!studentRecordInFile.is_open())
    {
        cerr << "Failed to open file.\n";
        return 1;
    }
    cout << "========================================================" << endl;
    cout << "-> GradeGrid: An Application to track Student records <-" << endl;
    cout << "========================================================" << endl;
    short int n;
    char choice;
    do
    {
        cout << "Login as\n1.Teacher\n2.Student\n3.Admin\n";
        cin >> n;
        switch (n)
        {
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
    deleteAllRecords();
}

void addNewStudent()
{
    Student *newStudent = new Student;
    cout << "Adding Student Record, Please Enter the following details" << endl;
    cout << "Enter Student Name:";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, newStudent->name);
    cout << "Enter Batch Year:";
    cin >> newStudent->regNumber.year;
    cout << "Enter Roll Number:";
    cin >> newStudent->regNumber.rollNumber;
    cout << "Enter marks:";
    cin >> newStudent->marks;
    cout << "Enter Grade:";
    cin >> newStudent->grade;
    newStudent->next = NULL;
    ofstream file("studentRecord.csv", ios::app);

    if (!file.is_open())
    {
        cerr << "Failed to open file.\n";
        return;
    }

    file << newStudent->name << ',' << newStudent->regNumber.year << ',' << newStudent->regNumber.rollNumber << ',' << newStudent->marks << ',' << newStudent->grade << endl;
    file.close();

    if (Students == NULL)
    {
        Students = newStudent;
        return;
    }
    Student *ptr = Students;
    while (ptr->next != NULL)
    {
        ptr = ptr->next;
    }
    ptr->next = newStudent;
}
void addNewTeacher()
{
    Teacher *newTeacher = new Teacher;
    cout << "Enter Username: ";
    cin >> newTeacher->username;
    cout << "Enter password: ";
    cin >> newTeacher->password;
    newTeacher->next = NULL;

    ofstream file("teacherRecord.csv", ios::app);
    if (!file.is_open())
    {
        cerr << "Failed to open file.\n";
        return;
    }

    file << newTeacher->username << ',' << newTeacher->password << endl;
    file.close();

    if (Teachers == NULL)
    {
        Teachers = newTeacher;
        return;
    }
    Teacher *ptr = Teachers;
    while (ptr->next != NULL)
    {
        ptr = ptr->next;
    }
    ptr->next = newTeacher;
}
bool isValidTeacher(string username, string password)
{
    if (Teachers == NULL)
    {
        return false;
    }
    Teacher *ptr = Teachers;
    while (ptr != NULL)
    {
        if (ptr->username == username && ptr->password == password)
            return true;
        ptr = ptr->next;
    }
    return false;
}
bool isValidStudent(int year, int rollNumber)
{
    if (Students == NULL)
    {
        return false;
    }
    Student *ptr = Students;
    while (ptr != NULL)
    {
        if (ptr->regNumber.year == year && ptr->regNumber.rollNumber == rollNumber)
            return true;
        ptr = ptr->next;
    }
    return false;
}
void printAllStudents()
{
    if (Students == NULL)
    {
        cout << "There are no Students";
    }
    Student *ptr = Students;
    cout << "\n<=========Student Records============>" << endl;
    while (ptr != NULL)
    {
        cout << "Name:" << ptr->name << endl;
        cout << "Arid Number:" << ptr->regNumber.year << "-ARID-" << ptr->regNumber.rollNumber << endl;
        cout << "Marks:" << ptr->marks << endl;
        cout << "Grade:" << ptr->grade << endl;
        cout << endl;
        ptr = ptr->next;
    }
}
Student *getStudentRecord(int year, int rollNumber)
{
    Student *ptr = Students;
    while (ptr != NULL)
    {
        if (ptr->regNumber.year == year && ptr->regNumber.rollNumber == rollNumber)
        {
            break;
        }
        ptr = ptr->next;
    }
    return ptr;
}
void deleteAllRecords()
{
    Student *ptr1 = Students;
    while (ptr1 != NULL)
    {
        Student *temp = ptr1->next;
        delete ptr1;
        ptr1 = temp;
    }
    Teacher *ptr2 = Teachers;
    while (ptr2 != NULL)
    {
        Teacher *temp2 = ptr2->next;
        delete ptr2;
        ptr2 = temp2;
    }
}
void launchTeacherPortal()
{
    string username;
    string password;
    cout << "Enter Username:";
    cin >> username;
    cout << "Enter Password: ";
    cin >> password;
    if (isValidTeacher(username, password))
    {
        cout << "<------------Teacher Portal--------------->";
        while (true)
        {
            cout << "Choose among the following options:" << endl;
            cout << "1.See all Student Records\n2.Update Student record\n3.Add new Student\n4.Exit\n";
            short int choice;
            cin >> choice;
            switch (choice)
            {
            case 1:
                printAllStudents();
                break;
            case 2:
            {
                int year;
                int rollNumber;
                int choice;
                cout << "Enter year:";
                cin >> year;
                cout << "Enter rollNumber";
                cin >> rollNumber;
                if (!isValidStudent(year, rollNumber))
                {
                    cout << "Invalid Arid Number!\n";
                    break;
                }
                Student *fetchedRecord = getStudentRecord(year, rollNumber);
                cout << "Choose what you wish to change:\n1.Name\n2.Marks\n3.Grade";
                cin >> choice;
                switch (choice)
                {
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
            {
                break;
            }
            case 4:
                return;
            default:
                cout << "Invalid Choice try again";
            }
        }
    }
    else
    {
        cout << "Invalid Username or password, ask Admin!";
        return;
    }
}
void launchStudentPortal()
{
    int year, rollNumber;
    cout << "Enter Batch year: ";
    cin >> year;
    cout << "Enter Roll Number:";
    cin >> rollNumber;
    bool exists = isValidStudent(year, rollNumber);
    if (exists)
    {
        Student *record = getStudentRecord(year, rollNumber);
        cout << "Your Record:" << endl;
        cout << "=======================================";
        cout << "Your Arid Number:" << record->regNumber.year << "-ARID-" << record->regNumber.rollNumber;
        cout << "Marks:" << record->marks;
        cout << "Grade:" << record->grade;
        cout << "=======================================";
    }
    else
    {
        cout << "Could not find Arid Number:" << year << "-ARID-" << rollNumber << endl;
        cout << "Ask Your Teacher to add you";
    }
}
void launchAdminPortal()
{
    int password;
    cout << "Enter Password for Admin:";
    cin >> password;
    if (password == 12345)
    {
        int choice;
        cout << "Admin Access Granted!";
    a:
        cout << "Enter a choice:\n1.Add new Teacher\n2.View Teachers Records\n";
        cin >> choice;
        switch (choice)
        {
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
    }
}
int loadStudentsFromCSV()
{
    int n = 0;
    ifstream file("studentRecord.csv");

    if (!file.is_open())
    {
        cerr << "Failed to open file.\n";
        return 1;
    }

    string line;
    getline(file, line);
    while (getline(file, line))
    {
        stringstream ss(line);
        string name, yearStr, rollNumberStr, marksStr, grade;

        // Split line by comma delimiter
        getline(ss, name, ',');
        getline(ss, yearStr, ',');
        getline(ss, rollNumberStr, ',');
        getline(ss, marksStr, ',');
        getline(ss, grade, ',');

        // Convert strings to numbers if needed
        int marks = stoi(marksStr);
        int year = stoi(yearStr);
        int rollNumber = stoi(rollNumberStr);

        Student *ptr = new Student;
        ptr->name = name;
        ptr->grade = grade;
        ptr->marks = marks;
        ptr->regNumber.year = year % 100;
        ptr->regNumber.rollNumber = rollNumber;
        ptr->next = NULL;

        if (Students == NULL)
            Students = ptr;
        else
        {
            ptr->next = Students;
            Students = ptr;
        }
        n++;
    }

    file.close();
    return n;
}
int loadTeachersFromCSV()
{
    int n = 0;
    ifstream file("teacherRecord.csv");

    if (!file.is_open())
    {
        cerr << "Failed to open file.\n";
        return 1;
    }

    string line;
    getline(file, line);
    while (getline(file, line))
    {
        stringstream ss(line);
        string username, password;

        // Split line by comma delimiter
        getline(ss, username, ',');
        getline(ss, password);

        Teacher *ptr = new Teacher;
        ptr->username = username;
        ptr->password = password;
        ptr->next = NULL;

        if (Teachers == NULL)
            Teachers = ptr;
        else
        {
            ptr->next = Teachers;
            Teachers = ptr;
        }
        n++;
    }

    file.close();
    return n;
}
void printAllTeachers()
{
    int n = 1;
    Teacher *ptr = Teachers;
    while (ptr != NULL)
    {
        cout << "Teacher Record " << n << endl;
        cout << "Username:" << ptr->username << endl;
        cout << "Password:" << ptr->password << endl;
        n++;
        ptr = ptr->next;
    }
}