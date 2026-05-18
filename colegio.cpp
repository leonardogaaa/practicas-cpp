//base de datos de una institución educativa, con operaciones CRUD (Crear, Leer, Actualizar, Eliminar) para gestionar estudiantes.
//mrd me lo autocompleto XDDD
// es un gestor de alumnos que permite gestionar una base de datos de un colegio 
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <limits>

using namespace std;

// ==========================================
// Clase Student
// ==========================================
class Student {
private:
    int id;
    string name;
    int age;
    string department;

public:
    Student(int id, string name, int age, string department) {
        this->id = id;
        this->name = name;
        this->age = age;
        this->department = department;
    }

    int getId() const { return id; }
    string getName() const { return name; }
    int getAge() const { return age; }
    string getDepartment() const { return department; }

    void display() const {
        cout << "ID: " << id << endl;
        cout << "Name: " << name << endl;
        cout << "Age: " << age << endl;
        cout << "Department: " << department << endl;
        cout << "---------------------------------" << endl;
    }

    void updateDetails(string newName, int newAge, string newDepartment) {
        name = newName;
        age = newAge;
        department = newDepartment;
    }
};

// ==========================================
// Clase StudentDatabase
// ==========================================
class StudentDatabase {
private:
    vector<Student> students;

    // Método auxiliar para buscar un estudiante por ID
    // Devuelve un iterador al estudiante si lo encuentra, o students.end() si no.
    vector<Student>::iterator findStudentById(int id) {
        for (auto it = students.begin(); it != students.end(); ++it) {
            if (it->getId() == id) {
                return it;
            }
        }
        return students.end();
    }

public:
    void addStudent(int id, string name, int age, string department) {
        if (findStudentById(id) != students.end()) {
            cout << "Error: Student with ID " << id << " already exists." << endl;
            return;
        }
        students.push_back(Student(id, name, age, department));
        cout << "Student added successfully." << endl;
    }

    void updateStudent(int id, string newName, int newAge, string newDepartment) {
        auto it = findStudentById(id);
        if (it != students.end()) {
            it->updateDetails(newName, newAge, newDepartment);
            cout << "Student details updated successfully." << endl;
        } else {
            cout << "Error: Student with ID " << id << " not found." << endl;
        }
    }

    void deleteStudent(int id) {
        auto it = findStudentById(id);
        if (it != students.end()) {
            students.erase(it);
            cout << "Student deleted successfully." << endl;
        } else {
            cout << "Error: Student with ID " << id << " not found." << endl;
        }
    }

    void displayAllStudents() const {
        if (students.empty()) {
            cout << "No students in the database." << endl;
            return;
        }
        for (const auto& student : students) {
            student.display();
        }
    }
};

// ==========================================
// Funciones Auxiliares de Limpieza
// ==========================================
void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void clearScreen() {
    // Nota: 'cls' funciona en Windows. Si usas Linux/macOS, puedes cambiarlo por "clear"
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

// ==========================================
// Función Principal (main)
// ==========================================
int main() {
    StudentDatabase db;
    int choice;
    
    // Variables temporales para captura de datos
    int id, age;
    string name, department;

    while (true) {
        clearScreen();
        cout << "=== Student Database Management System ===" << endl;
        cout << "1. Add Student" << endl;
        cout << "2. Update Student" << endl;
        cout << "3. Delete Student" << endl;
        cout << "4. Display All Students" << endl;
        cout << "5. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        if (cin.fail()) {
            cout << "Invalid choice. Please enter a number between 1 and 5." << endl;
            clearInputBuffer();
            cout << "Press Enter to continue...";
            cin.get();
            continue;
        }

        switch (choice) {
            case 1: // Add Student
                cout << "Enter ID: ";
                cin >> id;
                if (cin.fail()) {
                    cout << "Invalid ID. Please enter a valid number." << endl;
                    clearInputBuffer();
                    break;
                }
                cin.ignore(); // Limpiar el salto de línea pendiente

                cout << "Enter Name: ";
                getline(cin, name);

                cout << "Enter Age: ";
                cin >> age;
                if (cin.fail()) {
                    cout << "Invalid Age. Please enter a valid number." << endl;
                    clearInputBuffer();
                    break;
                }
                cin.ignore();

                cout << "Enter Department: ";
                getline(cin, department);

                db.addStudent(id, name, age, department);
                break;

            case 2: // Update Student
                cout << "Enter ID of the student to update: ";
                cin >> id;
                if (cin.fail()) {
                    cout << "Invalid ID." << endl;
                    clearInputBuffer();
                    break;
                }
                cin.ignore();

                cout << "Enter New Name: ";
                getline(cin, name);

                cout << "Enter New Age: ";
                cin >> age;
                if (cin.fail()) {
                    cout << "Invalid Age." << endl;
                    clearInputBuffer();
                    break;
                }
                cin.ignore();

                cout << "Enter New Department: ";
                getline(cin, department);

                db.updateStudent(id, name, age, department);
                break;

            case 3: // Delete Student
                cout << "Enter ID to delete: ";
                cin >> id;
                if (cin.fail()) {
                    cout << "Invalid ID." << endl;
                    clearInputBuffer();
                    break;
                }
                db.deleteStudent(id);
                break;

            case 4: // Display All Students
                db.displayAllStudents();
                break;

            case 5: // Exit
                cout << "Exiting..." << endl;
                return 0;

            default:
                cout << "Invalid choice. Please enter a number between 1 and 5." << endl;
                break;
        }

        cout << "\nPress Enter to continue...";
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Limpia cualquier residuo
        cin.get(); // Espera la pulsación de Enter
    }

    return 0;
}