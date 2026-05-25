#include <iostream>
#include <string>
#include <fstream>
#include <ctime>
#include <vector>
#include <cstring>

using namespace std;

// ============================================================
// ЗАВДАННЯ 1.1 — Послідовний пошук (останнього елемента)
// ============================================================

template <typename T>
int sequentialSearch(T arr[], int size, T key) {
    int index = -1;
    for (int i = 0; i < size; i++) {
        if (arr[i] == key) {
            index = i; // запам'ятовуємо останній знайдений
        }
    }
    return index;
}

// Специфікація для char* (порівняння рядків)
template <>
int sequentialSearch(char* arr[], int size, char* key) {
    int index = -1;
    for (int i = 0; i < size; i++) {
        if (strcmp(arr[i], key) == 0) {
            index = i;
        }
    }
    return index;
}

// ============================================================
// ЗАВДАННЯ 2.3 — Сортування вставками
// ============================================================

template <typename T>
void insertionSort(T arr[], int size) {
    for (int i = 1; i < size; i++) {
        T key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
}

// Специфікація для char*
template <>
void insertionSort(char* arr[], int size) {
    for (int i = 1; i < size; i++) {
        char* key = arr[i];
        int j = i - 1;
        while (j >= 0 && strcmp(arr[j], key) > 0) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
}

// ============================================================
// ЗАВДАННЯ 3.1 — Параметризований масив
// ============================================================

template <class T>
class MyArray {
private:
    T* data;
    int size;
public:
    // 1. Конструктор за замовчуванням
    MyArray() : data(nullptr), size(0) {}

    // 2. Конструктор з розміром
    MyArray(int s) : size(s) {
        data = new T[size];
        for(int i=0; i<size; i++) data[i] = T();
    }

    // 3. Конструктор копіювання
    MyArray(const MyArray& other) {
        size = other.size;
        data = new T[size];
        for (int i = 0; i < size; i++) data[i] = other.data[i];
    }

    // Деструктор
    ~MyArray() { delete[] data; }

    // Оператор []
    T& operator[](int index) {
        if (index < 0 || index >= size) {
            cout << "Помилка індексу!" << endl;
            return data[0];
        }
        return data[index];
    }

    // Оператор =
    MyArray& operator=(const MyArray& other) {
        if (this == &other) return *this;
        delete[] data;
        size = other.size;
        data = new T[size];
        for (int i = 0; i < size; i++) data[i] = other.data[i];
        return *this;
    }

    // Оператор + (додавання скаляра до всіх елементів)
    MyArray operator+(T val) {
        MyArray res(*this);
        for (int i = 0; i < size; i++) res.data[i] += val;
        return res;
    }

    // Оператор +=
    MyArray& operator+=(T val) {
        for (int i = 0; i < size; i++) data[i] += val;
        return *this;
    }

    // Оператор -
    MyArray operator-(T val) {
        MyArray res(*this);
        for (int i = 0; i < size; i++) res.data[i] -= val;
        return res;
    }

    // Оператор -=
    MyArray& operator-=(T val) {
        for (int i = 0; i < size; i++) data[i] -= val;
        return *this;
    }

    void display(string msg) {
        cout << msg << ": ";
        for (int i = 0; i < size; i++) cout << data[i] << " ";
        cout << endl;
    }

    int getSize() { return size; }
};

// ============================================================
// ЗАВДАННЯ 4.3 — Двохзв’язний список з ітератором
// ============================================================

template <typename T>
struct DNode {
    T data;
    DNode *next, *prev;
    DNode(T val) : data(val), next(nullptr), prev(nullptr) {}
};

template <typename T>
class DoublyLinkedList {
private:
    DNode<T> *head, *tail;
public:
    DoublyLinkedList() : head(nullptr), tail(nullptr) {}

    void pushBack(T val) {
        DNode<T>* newNode = new DNode<T>(val);
        if (!head) head = tail = newNode;
        else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
    }

    // Клас Ітератора
    class Iterator {
    private:
        DNode<T>* current;
    public:
        Iterator(DNode<T>* node) : current(node) {}
        T& operator*() { return current->data; }
        Iterator& operator++() { if (current) current = current->next; return *this; }
        Iterator& operator--() { if (current) current = current->prev; return *this; }
        bool operator!=(const Iterator& other) { return current != other.current; }
    };

    Iterator begin() { return Iterator(head); }
    Iterator end() { return Iterator(nullptr); }
};

// ============================================================
// ДОПОМІЖНІ ФУНКЦІЇ ВВОДУ
// ============================================================

void fillRandom(int arr[], int size) {
    for (int i = 0; i < size; i++) arr[i] = rand() % 100;
}

void fillFromFile(int arr[], int& size, string filename) {
    ifstream in(filename);
    if (!in) { cout << "Файл не знайдено!" << endl; return; }
    int i = 0;
    while (in >> arr[i] && i < 100) i++;
    size = i;
    in.close();
}

// ============================================================
// МЕНЮ
// ============================================================

int main() {
    srand(time(0));
    int choice;
    do {
        cout << "\n--- ЛАБОРАТОРНА РОБОТА №7 (ВАРІАНТ 8) ---" << endl;
        cout << "1. Завдання 1.1: Пошук останнього ключа" << endl;
        cout << "2. Завдання 2.3: Сортування вставками" << endl;
        cout << "3. Завдання 3.1: Параметризований масив" << endl;
        cout << "4. Завдання 4.3: Двохзв'язний список (Ітератор)" << endl;
        cout << "0. Вихід" << endl;
        cout << "Вибір: ";
        cin >> choice;

        if (choice == 1) {
            int n = 5, key;
            int a[5] = {1, 2, 3, 2, 1};
            cout << "Масив: 1 2 3 2 1. Введіть ключ для пошуку: ";
            cin >> key;
            int res = sequentialSearch(a, n, key);
            if (res != -1) cout << "Останній індекс: " << res << endl;
            else cout << "Не знайдено" << endl;

            char* s[] = {(char*)"abc", (char*)"def", (char*)"abc"};
            cout << "Рядки: abc, def, abc. Шукаємо 'abc'..." << endl;
            cout << "Результат специфікації: " << sequentialSearch(s, 3, (char*)"abc") << endl;
        }
        else if (choice == 2) {
            int n = 6;
            int a[6];
            cout << "1 - Рандом, 2 - Файл: ";
            int sub; cin >> sub;
            if (sub == 1) fillRandom(a, n);
            else fillFromFile(a, n, "data.txt");

            cout << "До сортування: ";
            for(int i=0; i<n; i++) cout << a[i] << " ";
            insertionSort(a, n);
            cout << "\nПісля сортування вставками: ";
            for(int i=0; i<n; i++) cout << a[i] << " ";
            cout << endl;
        }
        else if (choice == 3) {
            MyArray<double> arr(5);
            for (int i = 0; i < 5; i++) arr[i] = i * 1.5;
            arr.display("Початковий масив");

            arr += 10.0;
            arr.display("Після += 10.0");

            MyArray<double> arr2 = arr - 5.0;
            arr2.display("Новий масив (arr - 5.0)");
        }
        else if (choice == 4) {
            DoublyLinkedList<string> list;
            list.pushBack("Перший");
            list.pushBack("Другий");
            list.pushBack("Третій");

            cout << "Елементи списку через ітератор: " << endl;
            for (auto it = list.begin(); it != list.end(); ++it) {
                cout << "-> " << *it << endl;
            }
        }
    } while (choice != 0);

    return 0;
}