#include <iostream>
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
    char grade;
    Student *next;
};

struct Teacher
{
    string username;
    int password;
    Teacher *next;
};

Student *Students = NULL;
Teacher *Teachers = NULL;

bool isValidTeacher(string username, int password);
bool isValidStudent(int year, int rollNumber);
Student *getStudentRecord(int year, int rollNumber);
int printAllStudents();
void addNewStudent(Student *newStudent);
void addNewTeacher(Teacher *newTeacher);
void deleteAllRecords();

int main()
{
    cout << "========================================================" << endl;
    cout << "-> GradeGrid: An Application to track Student records <-" << endl;
    cout << "========================================================" << endl;
    short int n;
a:
    cout << "Login as\n1.Teacher\n2.Student\n3.Admin\n";
    cin >> n;
    switch (n)
    {
    case 1:
    {
        string username;
        int password;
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
                {
                    cout << "Printing Student Records";
                    if (printAllStudents() == 1)
                    {
                        cout << "There are no Students";
                    }
                    break;
                }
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
                    Student *newStudent = new Student;
                    cout << "Adding Student Record, Please Enter the following details" << endl;
                    cout << "Enter Student Name:";
                    cin >> newStudent->name;
                    cout << "Enter Batch Year:";
                    cin >> newStudent->regNumber.year;
                    cout << "Enter Roll Number:";
                    cin >> newStudent->regNumber.rollNumber;
                    cout << "Enter marks:";
                    cin >> newStudent->marks;
                    cout << "Enter Grade:";
                    cin >> newStudent->grade;
                    newStudent->next = NULL;
                    addNewStudent(newStudent);
                    break;
                }
                case 4:
                    goto a;
                    break;
                default:
                    cout << "Invalid Choice try again";
                }
            }
        }
        else
        {
            cout << "Invalid Username or password, ask Admin!";
            goto a;
        }
        break;
    }
    case 2:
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
        break;
    }
    case 3:
    {
        int password;
        cout << "Enter Admin Password:";
        cin >> password;
        if (password == 12345)
        {
            Teacher *newTeacher = new Teacher;
            cout << "You can add Teachers" << endl;
            cout << "Enter Username: ";
            cin >> newTeacher->username;
            cout << "Enter password: ";
            cin >> newTeacher->password;
            addNewTeacher(newTeacher);
            goto a;
        }
        else
        {
            cout << "Invalid Password for Admin";
            goto a;
        }
    }
    default:
        cout << "Invalid Choice! Try again";
    }
    deleteAllRecords();
}

void addNewStudent(Student *newStudent)
{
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

void addNewTeacher(Teacher *newTeacher)
{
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

bool isValidTeacher(string username, int password)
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

int printAllStudents()
{
    if (Students == NULL)
        return 1;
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
    return 0;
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