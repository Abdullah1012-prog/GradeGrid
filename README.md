# GradeGrid

GradeGrid is a console-based student record management system written in C++. It uses singly linked lists and custom structures to manage student and teacher records dynamically during a program session.

The application provides separate workflows for administrators, teachers, and students.

## Features

### Administrator

- Login using the admin password
- Create and add teacher accounts to the in-memory teacher list

### Teacher

- Login with a username and password added by the administrator
- View all student records
- Add a new student record
- Update a student's name, marks, or grade

### Student

- Enter a batch year and roll number to look up a record
- View the matching ARID number, marks, and grade

## Data Model

Each record is stored in a singly linked list:

- `Student` — name, ARID number, marks, grade, and next-node pointer
- `Teacher` — username, password, and next-node pointer
- `AridNumber` — batch year and roll number

The program creates nodes with `new` and removes all allocated student and teacher nodes at shutdown.

## Requirements

- A C++ compiler with C++98 or newer support
  - G++ / GCC
  - Clang
  - MSVC
- A terminal or command prompt

## Build and Run

Clone the repository:

```bash
git clone https://github.com/Abdullah1012-prog/GradeGrid.git
cd GradeGrid
```

Compile the source file:

```bash
g++ -std=c++11 -Wall -Wextra GradeGrid.cpp -o GradeGrid
```

Run the compiled program:

**Linux/macOS:**

```bash
./GradeGrid
```

**Windows (Command Prompt):**

```bat
GradeGrid.exe
```

### Using GCC directly

```bash
g++ GradeGrid.cpp -o GradeGrid
```

## How to Use

When the program starts, choose one of three roles:

```text
1. Teacher
2. Student
3. Admin
```

### Add a Teacher Account

1. Select `Admin`.
2. Enter the admin password: `12345`
3. Enter the teacher username and password.
4. The teacher account is added to the active session.

### Teacher Workflow

1. Select `Teacher`.
2. Enter the teacher username and password.
3. Choose an available action:
   - View all student records
   - Update a student's name, marks, or grade
   - Add a new student
   - Return to the login menu

### Student Lookup

1. Select `Student`.
2. Enter the batch year.
3. Enter the roll number.
4. The matching ARID number, marks, and grade are displayed.

For example, a record with batch year `2024` and roll number `123` is represented as:

```text
2024-ARID-123
```

## Example

```text
========================================================
-> GradeGrid: An Application to track Student records <-
========================================================
Login as
1.Teacher
2.Student
3.Admin
```

## Project Structure

```text
GradeGrid/
├── GradeGrid.cpp   # Application source code
└── README.md       # Project documentation
```

## Important Notes

- Records are held in memory only and are lost when the program exits.
- Teacher accounts do not persist after the program is closed.
- There is no database or file-storage implementation.
- The admin password and teacher passwords are stored as plain values for demonstration purposes.
- This project is intended as a data structures and console application exercise, not as a production authentication or record-management system.

## Possible Improvements

- Add persistent storage using files or a database
- Replace numeric passwords with secure credential handling
- Add password hashing and role-based permissions
- Use `getline()` for full names and usernames
- Validate duplicate ARID numbers and invalid marks
- Add searching, sorting, and deletion operations
- Add unit tests and stronger input validation

## License

No license has been specified for this repository. Please contact the repository owner before using or distributing the project as part of a commercial or public project.
