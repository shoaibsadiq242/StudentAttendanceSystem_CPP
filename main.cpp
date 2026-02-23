#include <iostream>
#include <string>
using namespace std;

struct Subject {
    string name;
    int* attendance;
    int maxClasses;
    int currentClass;
    int presentCount;
};

struct Student {
    int id;
    string name;
    Subject* subjects;
    int subjectCount;
    int subjectCapacity;
};

class AttendanceSystem {
private:
    Student* students;
    int totalStudents;
    int capacity;
    int maxClasses;

    void resizeStudents() {
        int newCapacity = capacity * 2;
        Student* newArr = new Student[newCapacity];
        for (int i = 0; i < totalStudents; i++)
            newArr[i] = students[i];
        delete[] students;
        students = newArr;
        capacity = newCapacity;
    }

    bool isIdUnique(int id) {
        for (int i = 0; i < totalStudents; i++)
            if (students[i].id == id)
                return false;
        return true;
    }

public:
    AttendanceSystem(int cap = 2, int classes = 30) {
        capacity = cap;
        totalStudents = 0;
        maxClasses = classes;
        students = new Student[capacity];
    }

    ~AttendanceSystem() {
        for (int i = 0; i < totalStudents; i++) {
            for (int j = 0; j < students[i].subjectCount; j++)
                delete[] students[i].subjects[j].attendance;
            delete[] students[i].subjects;
        }
        delete[] students;
    }

    void addStudent() {
        if (totalStudents == capacity)
            resizeStudents();

        Student s;
        s.subjectCount = 0;
        s.subjectCapacity = 2;
        s.subjects = new Subject[s.subjectCapacity];

        cout << "\nEnter Student ID: ";
        cin >> s.id;

        if (!isIdUnique(s.id)) {
            cout << "ID already exists!\n";
            delete[] s.subjects;
            return;
        }

        cout << "Enter Student Name: ";
        cin.ignore();
        getline(cin, s.name);

        students[totalStudents++] = s;
        cout << "Student Added Successfully!\n";
    }

    void addSubject() {
        int id;
        cout << "\nEnter Student ID to add subject: ";
        cin >> id;

        for (int i = 0; i < totalStudents; i++) {
            if (students[i].id == id) {
                if (students[i].subjectCount == students[i].subjectCapacity) {
                    // resize subjects
                    int newCap = students[i].subjectCapacity * 2;
                    Subject* newArr = new Subject[newCap];
                    for (int j = 0; j < students[i].subjectCount; j++)
                        newArr[j] = students[i].subjects[j];
                    delete[] students[i].subjects;
                    students[i].subjects = newArr;
                    students[i].subjectCapacity = newCap;
                }

                Subject sub;
                cout << "Enter Subject Name: ";
                cin.ignore();
                getline(cin, sub.name);
                sub.maxClasses = maxClasses;
                sub.currentClass = 0;
                sub.presentCount = 0;
                sub.attendance = new int[maxClasses];
                for (int j = 0; j < maxClasses; j++)
                    sub.attendance[j] = -1;

                students[i].subjects[students[i].subjectCount++] = sub;
                cout << "Subject Added Successfully!\n";
                return;
            }
        }
        cout << "Student Not Found.\n";
    }

    void markAttendance() {
        int id;
        cout << "\nEnter Student ID: ";
        cin >> id;

        for (int i = 0; i < totalStudents; i++) {
            if (students[i].id == id) {
                if (students[i].subjectCount == 0) {
                    cout << "No subjects assigned to this student.\n";
                    return;
                }

                cout << "Select Subject:\n";
                for (int j = 0; j < students[i].subjectCount; j++)
                    cout << j + 1 << ". " << students[i].subjects[j].name << endl;

                int subChoice;
                cin >> subChoice;
                if (subChoice < 1 || subChoice > students[i].subjectCount) {
                    cout << "Invalid choice.\n";
                    return;
                }

                Subject& sub = students[i].subjects[subChoice - 1];
                if (sub.currentClass >= sub.maxClasses) {
                    cout << "All classes completed for this subject.\n";
                    return;
                }

                cout << "Marking attendance for Class " << sub.currentClass + 1
                    << " (1=Present, 0=Absent): ";
                int status;
                cin >> status;

                sub.attendance[sub.currentClass] = status;
                if (status == 1) sub.presentCount++;
                sub.currentClass++;

                cout << "Attendance Marked Successfully!\n";
                return;
            }
        }
        cout << "Student Not Found.\n";
    }

    void calculatePercentage() {
        int id;
        cout << "\nEnter Student ID: ";
        cin >> id;

        for (int i = 0; i < totalStudents; i++) {
            if (students[i].id == id) {
                if (students[i].subjectCount == 0) {
                    cout << "No subjects assigned.\n";
                    return;
                }

                cout << "Select Subject:\n";
                for (int j = 0; j < students[i].subjectCount; j++)
                    cout << j + 1 << ". " << students[i].subjects[j].name << endl;

                int subChoice;
                cin >> subChoice;
                if (subChoice < 1 || subChoice > students[i].subjectCount) {
                    cout << "Invalid choice.\n";
                    return;
                }

                Subject& sub = students[i].subjects[subChoice - 1];

                if (sub.currentClass == 0) {
                    cout << "No classes conducted yet.\n";
                    return;
                }

                double percentage = (sub.presentCount * 100.0) / sub.currentClass;
                cout << "\nSubject: " << sub.name << endl;
                cout << "Classes Conducted: " << sub.currentClass << endl;
                cout << "Attendance Percentage: " << percentage << "%\n";
                if (percentage < 75)
                    cout << "Warning: Low Attendance!\n";

                return;
            }
        }
        cout << "Student Not Found.\n";
    }

    void searchStudent() {
        int id;
        cout << "\nEnter Student ID: ";
        cin >> id;

        for (int i = 0; i < totalStudents; i++) {
            if (students[i].id == id) {
                cout << "\nName: " << students[i].name << endl;
                if (students[i].subjectCount == 0) {
                    cout << "No subjects assigned.\n";
                    return;
                }

                for (int j = 0; j < students[i].subjectCount; j++) {
                    Subject& sub = students[i].subjects[j];
                    cout << "Subject: " << sub.name << endl;
                    cout << "Classes Conducted: " << sub.currentClass
                        << ", Present: " << sub.presentCount << endl;
                }
                return;
            }
        }
        cout << "Student Not Found.\n";
    }
};

int main() {
    AttendanceSystem system;

    int choice;
    do {
        cout << "\n===== Student Attendance System =====\n";
        cout << "1. Add Student\n";
        cout << "2. Add Subject to Student\n";
        cout << "3. Mark Attendance\n";
        cout << "4. Calculate Attendance Percentage\n";
        cout << "5. Search Student\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1: system.addStudent(); break;
        case 2: system.addSubject(); break;
        case 3: system.markAttendance(); break;
        case 4: system.calculatePercentage(); break;
        case 5: system.searchStudent(); break;
        case 6: cout << "Exiting...\n"; break;
        default: cout << "Invalid choice.\n";
        }
    } while (choice != 6);

    return 0;
}