# Student Attendance Management System (C++)

A console-based Student Attendance Management System developed using C++. This system allows users to manage student records, add subjects, mark attendance, calculate attendance percentage, and search for student details.

---

## 📌 Project Overview

The system manages multiple students and their subjects using dynamic arrays. Each student can have multiple subjects, and attendance is recorded for each class conducted. The program provides warnings for low attendance and allows for searching and reporting individual student records.

---

## 🚀 Features

* Add new students with unique ID validation
* Add subjects to students
* Mark attendance for each class
* Calculate attendance percentage per subject
* Warn students with attendance below 75%
* Search students and display subject-wise attendance
* Dynamic memory allocation to handle growing data
* Menu-driven interactive console interface

---

## 🏗️ Core Concepts Used

* Structures (`struct Student`, `struct Subject`)
* Classes and Objects
* Encapsulation
* Dynamic memory allocation using `new` and `delete`
* Array resizing logic for students and subjects
* Attendance calculations and percentage logic

---

## 🛠️ How to Run

```bash
# Compile the program
g++ main.cpp -o attendance

# Run the program
./attendance        # Linux / Mac
attendance.exe      # Windows
```

---

## 📋 How It Works

1. Students are added with unique IDs.
2. Subjects are assigned to each student.
3. Attendance is marked for each class.
4. The system calculates attendance percentage per subject and gives warnings if below 75%.
5. Users can search students to view their subjects and attendance records.
6. The program continues running until the user chooses to exit.

---

## 📂 Project Structure

* `main.cpp` – Contains the Student and Subject structures, AttendanceSystem class, and complete menu-driven application logic.

---

## 🎯 Learning Outcome

This project demonstrates practical implementation of dynamic memory management, structured data handling, and basic reporting logic in C++. It simulates a real-world attendance tracking system for students and subjects.

---

## 📄 License

This project is created for educational purposes and personal practice.

---

## 👨‍💻 Author

Malik Shoaib.
