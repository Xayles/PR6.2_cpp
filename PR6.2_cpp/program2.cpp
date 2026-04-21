#include <iostream>
#include <set>
#include <stack>
#include <string>
#include <algorithm>
#include <windows.h>

using namespace std;

// Користувацький тип даних
class Student {
private:
    string name;
    int id;
    double grade;

public:
    // Конструктори
    Student() : name(""), id(0), grade(0.0) {}
    Student(string n, int i, double g) : name(n), id(i), grade(g) {}

    // Оператор порівняння для set (за id)
    bool operator<(const Student& other) const {
        return id < other.id;
    }

    // Оператор рівності
    bool operator==(const Student& other) const {
        return id == other.id;
    }

    // Геттери
    string getName() const { return name; }
    int getId() const { return id; }
    double getGrade() const { return grade; }

    // Виведення інформації
    void print() const {
        cout << "{ID:" << id << ", Ім'я:" << name << ", Оцінка:" << grade << "}";
    }
};

// Функція для виведення set студентів
void printStudentSet(const set<Student>& s, const string& name) {
    cout << name << ": ";
    for (set<Student>::const_iterator it = s.begin(); it != s.end(); ++it) {
        it->print();
        cout << " ";
    }
    cout << endl;
}

// Функція для виведення stack студентів
void printStudentStack(stack<Student> st, const string& name) {
    cout << name << " (від вершини до дна):\n";
    int count = 1;
    while (!st.empty()) {
        cout << "  " << count++ << ". ";
        st.top().print();
        cout << endl;
        st.pop();
    }
}

int main() {

    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);


    cout << "========== ПРОГРАМА №2 ==========" << endl;
    cout << "Контейнер: set, Тип даних: Student (користувацький)\n" << endl;

    // 1. Створити об'єкт-контейнер і заповнити його даними
    set<Student> students;
    students.insert(Student("Іван Петренко", 101, 85.5));
    students.insert(Student("Марія Шевченко", 105, 92.0));
    students.insert(Student("Олексій Коваленко", 103, 78.5));
    students.insert(Student("Наталія Бондар", 108, 88.0));
    students.insert(Student("Андрій Лисенко", 102, 91.5));

    printStudentSet(students, "Початковий контейнер");

    // 2. Переглянути контейнер
    cout << "\n--- Перегляд контейнера ---" << endl;
    cout << "Кількість студентів: " << students.size() << endl;
    printStudentSet(students, "Вміст контейнера");

    // 3. Змінити контейнер, видаливши одні елементи і замінивши інші
    cout << "\n--- Зміна контейнера ---" << endl;
    // Видаляємо студентів з ID 103 та 108
    students.erase(Student("", 103, 0));
    students.erase(Student("", 108, 0));
    cout << "Після видалення студентів з ID 103 та 108: ";
    printStudentSet(students, "");

    // Заміна: видаляємо студента з ID 102 і додаємо нового
    students.erase(Student("", 102, 0));
    students.insert(Student("Вікторія Мороз", 109, 94.0));
    cout << "Після заміни (ID102 -> ID109): ";
    printStudentSet(students, "");

    // 4. Переглянути контейнер, використовуючи ітератори
    cout << "\n--- Перегляд з ітераторами ---" << endl;
    cout << "Студенти (через ітератори):\n";
    for (set<Student>::iterator it = students.begin(); it != students.end(); ++it) {
        cout << "  ";
        it->print();
        cout << endl;
    }

    // 5. Створити другий контейнер (stack) і заповнити його даними
    cout << "\n--- Створення другого контейнера (stack) ---" << endl;
    stack<Student> studentStack;
    studentStack.push(Student("Дмитро Гриценко", 201, 87.0));
    studentStack.push(Student("Олена Павленко", 202, 93.5));
    studentStack.push(Student("Сергій Руденко", 203, 79.0));

    printStudentStack(studentStack, "Другий контейнер (stack)");

    // 6. Змінити перший контейнер: видалити n елементів після заданого
    cout << "\n--- Зміна першого контейнера ---" << endl;

    // Відновлюємо students для демонстрації
    students.clear();
    students.insert(Student("Іван Петренко", 101, 85.5));
    students.insert(Student("Андрій Лисенко", 102, 91.5));
    students.insert(Student("Олексій Коваленко", 103, 78.5));
    students.insert(Student("Марія Шевченко", 105, 92.0));
    students.insert(Student("Наталія Бондар", 108, 88.0));
    printStudentSet(students, "Перший контейнер (відновлений)");

    // Видаляємо 2 елементи після студента з ID 102
    Student targetStudent("", 102, 0);
    int n = 2;
    set<Student>::iterator it = students.find(targetStudent);
    if (it != students.end()) {
        ++it;
        set<Student>::iterator endIt = it;
        for (int i = 0; i < n && endIt != students.end(); i++) {
            ++endIt;
        }
        students.erase(it, endIt);
        cout << "Після видалення " << n << " студентів після ID 102: ";
        printStudentSet(students, "");
    }

    // Додаємо всі елементи з stack в set
    stack<Student> tempStack = studentStack;
    while (!tempStack.empty()) {
        students.insert(tempStack.top());
        tempStack.pop();
    }
    printStudentSet(students, "Перший контейнер після додавання елементів з stack");

    // 7. Переглянути перший і другий контейнери
    cout << "\n--- Фінальний перегляд ---" << endl;
    printStudentSet(students, "Перший контейнер (set)");
    printStudentStack(studentStack, "Другий контейнер (stack)");

    return 0;
}