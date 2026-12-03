//програма вводить дані студентів, виконує фізичне та індексне сортування за заданими критеріями 
//здійснює бінарний пошук студента.
#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

enum Specialty { 
    ComputerScience = 1,
    Informatics,
    MathematicsEconomics,
    PhysicsInformatics,
    LaborTraining
};

struct Student {
    string surname;
    int course;
    Specialty specialty;
    int physics;
    int mathematics;
    int informatics;
};

double Average(Student s);
void InputStudents(Student* students, int n);
void PrintStudents(Student* students, int n);
void SortStudents(Student* students, int n);
int BinarySearch(Student* students, int n, Student key);
void IndexSort(Student* students, int* index, int n);
void InputStudent(Student& key);

#ifndef UNIT_TEST
int main(){
    int n = 2, choice, result;
    Student key;
    Student students[2];

    InputStudents(students, n);

    cout << "1 - Фізичне сортування" << endl;
    cout << "2 - Індексне сортування" << endl;
    cout << "3 - Бінарний пошук" << endl;
    cout << "Ваш вибір: "; cin >> choice;

    if (choice == 1) {
        SortStudents(students, n);
        PrintStudents(students, n);
    }
    else if (choice == 2) {
        int index[2];
        IndexSort(students, index, n);

        cout << "\nІндексне сортування:\n";
        for (int i = 0; i < n; i++) {
            cout << students[index[i]].surname
                 << "  Середній бал: " << Average(students[index[i]])
                 << "  Математика: " << students[index[i]].mathematics
                 << endl;
        }
    }
    else if (choice == 3) {
        SortStudents(students, n);

        InputStudent(key);

        result = BinarySearch(students, n, key);

        if (result != -1)
            cout << "Студента знайдено: " << students[result].surname;
        else
            cout << "Студента не знайдено";
    }


    return 0;
}
#endif

double Average(Student s){
    return (s.physics + s.mathematics + s.informatics) / 3.0;
}

void InputStudents(Student* students, int n) {
    int spec;

    for (int i = 0; i < n; i++) {
        cout << "Студент " << i + 1 << endl;

        cout << "Прізвище: "; cin >> students[i].surname;

        cout << "Курс: "; cin >> students[i].course;

        cout << "Спеціальність (1-5): "; cin >> spec;
        students[i].specialty = (Specialty)spec;

        cout << "Фізика: "; cin >> students[i].physics;

        cout << "Математика: "; cin >> students[i].mathematics;

        cout << "Інформатика: "; cin >> students[i].informatics;
    }
}

void PrintStudents(Student* students, int n) {
    cout << endl;
    cout << left << setw(5)  << "№" << setw(15) << "Прізвище" << setw(8)  << "Курс" << setw(15) << "Спец." << setw(10) << "Фізика" << setw(10) << "Матем." << setw(10) << "Інформ." << endl;
    for (int i = 0; i < n; i++) {
        cout << left << setw(5) << i + 1 << setw(15) << students[i].surname << setw(8) << students[i].course << setw(15) << students[i].specialty << setw(10) << students[i].physics << setw(10) << students[i].mathematics << setw(10) << students[i].informatics << endl;
    }
}

void SortStudents(Student* students, int n) {
    Student temp;

    for (int i = 0; i < n - 1; i++) {

        for (int j = 0; j < n - 1 - i; j++) {
            if (Average(students[j]) > Average(students[j + 1]) ||
                (Average(students[j]) == Average(students[j + 1]) &&
                 students[j].mathematics > students[j + 1].mathematics) ||
                (Average(students[j]) == Average(students[j + 1]) &&
                 students[j].mathematics == students[j + 1].mathematics &&
                 students[j].surname > students[j + 1].surname)) {

                temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
            }
        }
    }
}


void IndexSort(Student* students, int* index, int n) {
    int temp, a, b;

    for (int i = 0; i < n; i++) {
        index[i] = i;
    }

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            a = index[j];
            b = index[j + 1];

            if (Average(students[a]) > Average(students[b]) || (Average(students[a]) == Average(students[b]) &&
                 students[a].mathematics > students[b].mathematics) || (Average(students[a]) == Average(students[b]) &&
                 students[a].mathematics == students[b].mathematics && students[a].surname > students[b].surname)) {

                temp = index[j];
                index[j] = index[j + 1];
                index[j + 1] = temp;
            }
        }
    }
}

int BinarySearch(Student* students, int n, Student key) {
    int left = 0, right = n - 1, mid;

    while (left <= right) {
        mid = (left + right) / 2;

        if (Average(students[mid]) == Average(key) &&
            students[mid].mathematics == key.mathematics &&
            students[mid].surname == key.surname) {
            return mid;
        }

        if (Average(students[mid]) < Average(key) ||
            (Average(students[mid]) == Average(key) &&
             students[mid].mathematics < key.mathematics) ||
            (Average(students[mid]) == Average(key) &&
             students[mid].mathematics == key.mathematics &&
             students[mid].surname < key.surname)) {
            left = mid + 1;
        }
        else {
            right = mid - 1;
        }
    }

    return -1;
}

void InputStudent(Student& key) {
    cout << "Прізвище: ";
    cin >> key.surname;

    cout << "Фізика: ";
    cin >> key.physics;

    cout << "Математика: ";
    cin >> key.mathematics;

    cout << "Інформатика: ";
    cin >> key.informatics;
}