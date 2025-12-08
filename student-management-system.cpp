#include <iostream>
#include <fstream>

using namespace std;

class Student {
public:
    int roll;
    string name;
    float marks;

    void input() {
        cout << "Enter Roll No: ";
        cin >> roll;
        cout << "Enter Name: ";
        cin >> name;
        cout << "Enter Marks: ";
        cin >> marks;
    }

    void display() {
        cout << "Roll: " << roll 
             << "  Name: " << name 
             << "  Marks: " << marks << endl;
    }
};

void addStudent() {
    Student s;
    s.input();

    ofstream fout("students.txt", ios::app);
    fout << s.roll << " " << s.name << " " << s.marks << "\n";
    fout.close();

    cout << "Student added successfully!\n";
}

void displayStudents() {
    ifstream fin("students.txt");
    Student s;

    while (fin >> s.roll >> s.name >> s.marks) {
        s.display();
    }

    fin.close();
}

void searchStudent() {
    int r;
    cout << "Enter roll number to search: ";
    cin >> r;

    ifstream fin("students.txt");
    Student s;
    bool found = false;

    while (fin >> s.roll >> s.name >> s.marks) {
        if (s.roll == r) {
            cout << "Student Found:\n";
            s.display();
            found = true;
            break;
        }
    }
    fin.close();

    if (!found) 
        cout << "Student not found!\n";
}

void deleteStudent() {
    int r;
    cout << "Enter roll number to delete: ";
    cin >> r;

    ifstream fin("students.txt");
    ofstream fout("temp.txt");

    Student s;
    bool deleted = false;

    while (fin >> s.roll >> s.name >> s.marks)
    {
        if (s.roll == r) 
        {
            deleted = true;  
        } 
        else 
        {
            fout << s.roll << " " << s.name << " " << s.marks << "\n";
        }
    }

    fin.close();
    fout.close();

    remove("students.txt");  
    rename("temp.txt", "students.txt");

    if (deleted)
        cout << "Student deleted successfully!\n";
    else
        cout << "Student not found!\n";
}

int main() {
    int choice;
    while (true) 
    {
        cout << "\n---- Student Management System ----\n";
        cout << "1. Add Student\n2. Display All\n3. Search Student\n4. Delete Student\n5.Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
    
        switch (choice) 
        {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: deleteStudent(); break;
            case 5: return 0; 
            default: cout << "Invalid choice!\n";
        }
    }
}
