#include <iostream>
#include <vector>
#include <string>
#include <random>
#include <chrono>
#include <algorithm>
#include <climits>
#include <iomanip>
#include <limits>
#include <functional>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

template<typename T>
class DoublyLinkedList {
private:
    struct Node {
        T data;
        Node* prev;
        Node* next;
        Node(const T& d) : data(d), prev(nullptr), next(nullptr) {}
    };

    Node* head;
    Node* tail;
    size_t sz;

public:
    DoublyLinkedList() : head(nullptr), tail(nullptr), sz(0) {}
    ~DoublyLinkedList() { clear(); }

    void clear() {
        while (head) {
            Node* tmp = head;
            head = head->next;
            delete tmp;
        }
        tail = nullptr;
        sz = 0;
    }

    bool empty() const { return sz == 0; }
    size_t size() const { return sz; }

    // Добавление в начало списка
    void push_front(const T& val) {
        Node* node = new Node(val);
        if (empty()) {
            head = tail = node;
        } else {
            node->next = head;
            head->prev = node;
            head = node;
        }
        ++sz;
    }

    // Добавление в конец списка
    void push_back(const T& val) {
        Node* node = new Node(val);
        if (empty()) {
            head = tail = node;
        } else {
            tail->next = node;
            node->prev = tail;
            tail = node;
        }
        ++sz;
    }

    // Добавление в произвольное место
    void insert(size_t pos, const T& val) {
        if (pos > sz) return;
        if (pos == 0) { push_front(val); return; }
        if (pos == sz) { push_back(val); return; }

        Node* curr = head;
        for (size_t i = 0; i < pos; ++i) curr = curr->next;

        Node* node = new Node(val);
        node->prev = curr->prev;
        node->next = curr;
        curr->prev->next = node;
        curr->prev = node;
        ++sz;
    }

    // Удаление по индексу
    void remove(size_t pos) {
        if (pos >= sz) return;

        Node* curr = head;
        for (size_t i = 0; i < pos; ++i) curr = curr->next;

        if (curr->prev) curr->prev->next = curr->next;
        else head = curr->next;
        if (curr->next) curr->next->prev = curr->prev;
        else tail = curr->prev;

        delete curr;
        --sz;
    }

    // Итератор
    class Iterator {
    private:
        Node* curr;
    public:
        Iterator(Node* p = nullptr) : curr(p) {}
        T& operator*() { return curr->data; }
        Iterator& operator++() { if (curr) curr = curr->next; return *this; }
        Iterator operator++(int) { Iterator tmp = *this; ++(*this); return tmp; }
        bool operator!=(const Iterator& other) const { return curr != other.curr; }
    };

    Iterator begin() { return Iterator(head); }
    Iterator end() { return Iterator(nullptr); }

    // Перемешивание
    void shuffle() {
        if (sz <= 1) return;
        vector<T> elements;
        for (Iterator it = begin(); it != end(); ++it) {
            elements.push_back(*it);
        }
        random_device rd;
        mt19937 g(rd());
        std::shuffle(elements.begin(), elements.end(), g);
        clear();
        for (const auto& e : elements) push_back(e);
    }

    // Сортировка вставками (из первой лабораторной работы)
    void insertion_sort() {
        if (sz <= 1) return;

        Node* sorted = nullptr;
        Node* curr = head;

        while (curr) {
            Node* next = curr->next;

            // Поиск места для вставки в отсортированную часть
            if (!sorted || sorted->data >= curr->data) {
                curr->next = sorted;
                if (sorted) sorted->prev = curr;
                sorted = curr;
                sorted->prev = nullptr;
            } else {
                Node* temp = sorted;
                const T& curVal = curr->data;
                std::less<T> cmp;
                while (temp->next && cmp(temp->next->data, curVal)) {
                    temp = temp->next;
                }
                curr->next = temp->next;
                if (temp->next) temp->next->prev = curr;
                temp->next = curr;
                curr->prev = temp;
            }
            curr = next;
        }
        head = sorted;
        // Обновляем tail
        Node* t = head;
        while (t && t->next) t = t->next;
        tail = t;
    }
};

// Person
struct Person {
    string surname;
    string name;
    string patronymic;
    int birth_year;

    // Оператор для корректной работы фильтрации и сравнения
    bool operator>(const Person& other) const {
        return birth_year > other.birth_year;
    }
};

// Интерактивное меню
template<typename T>
void interactiveMenu(DoublyLinkedList<T>& list) {
    int choice;
    T value;
    size_t pos;

    while (true) {
        cout << "\n1. Добавить в начало списка\n";
        cout << "2. Добавить в конец списка\n";
        cout << "3. Добавить в произвольное место списка по индексу\n";
        cout << "4. Удалить элемент списка по индексу\n";
        cout << "5. Вывести полный список\n";
        cout << "6. Выход из интерактивного меню\n";
        cout << "Выберите действие: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ошибка! Введите число от 1 до 6.\n";
            continue;
        }

        if (choice == 6) break;

        if (choice == 1 || choice == 2 || choice == 3) {
            cout << "Введите значение: ";
            if (!(cin >> value)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Ошибка ввода значения! Пожалуйста, попробуйте снова.\n";
                continue;
            }
        }
        if (choice == 3 || choice == 4) {
            cout << "Введите индекс: ";
            if (!(cin >> pos)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Ошибка индекса! Пожалуйста, попробуйте снова.\n";
                continue;
            }
        }

        switch (choice) {
            case 1: list.push_front(value);  cout << "Успешно добавлено в начало!\n"; break;
            case 2: list.push_back(value);   cout << "Успешно добавлено в конец!\n"; break;
            case 3: list.insert(pos, value); cout << "Успешно добавлено по индексу!\n"; break;
            case 4: list.remove(pos);        cout << "Успешно удалено!\n"; break;
            case 5:
                cout << "Список (" << list.size() << " элементов): ";
                for (auto& x : list) cout << x << " ";
                cout << endl;
                break;
            default: cout << "Неверный выбор!\n";
        }
    }
}

int main() {
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif

    cout << "Двусвязный список (вариант 1)\n\n";

    random_device rd;
    mt19937 gen(rd());

    // Первый тест
    DoublyLinkedList<int> intList;
    uniform_int_distribution<int> intDist(-1000, 1000);
    for (int i = 0; i < 1000; ++i) intList.push_back(intDist(gen));

    long long sum = 0;
    int minVal = INT_MAX, maxVal = INT_MIN;
    for (auto it = intList.begin(); it != intList.end(); ++it) {
        int v = *it;
        sum += v;
        minVal = min(minVal, v);
        maxVal = max(maxVal, v);
    }
    double avg = static_cast<double>(sum) / intList.size();

    cout << "Тест 1 (1000 целых чисел):\n";
    cout << "Сумма = " << sum
         << " | Среднее = " << fixed << setprecision(2) << avg
         << " | Мин = " << minVal << " | Макс = " << maxVal << "\n\n";

    // Второй тест
    DoublyLinkedList<string> strList;
    vector<string> samples = {"apple", "banana", "cherry", "date", "elderberry",
                              "fig", "grape", "honeydew", "kiwi", "lemon"};
    for (const auto& s : samples) strList.push_back(s);
    strList.insert(5, "MANGO");
    strList.remove(3);

    cout << "Тест 2 (строки):\n";
    for (auto& s : strList) cout << s << " ";
    cout << "\n\n";

    // Третий тест
    vector<string> surnames = {"Иванов", "Петров", "Сидоров", "Смирнов", "Кузнецов"};
    vector<string> names     = {"Иван", "Пётр", "Алексей", "Дмитрий", "Сергей"};
    vector<string> patron    = {"Иванович", "Петрович", "Алексеевич", "Дмитриевич", "Сергеевич"};

    uniform_int_distribution<size_t> idx(0, 4);
    uniform_int_distribution<int> year(1980, 2020);

    DoublyLinkedList<Person> people;
    for (int i = 0; i < 100; ++i) {
        Person p;
        p.surname = surnames[idx(gen)];
        p.name = names[idx(gen)];
        p.patronymic = patron[idx(gen)];
        p.birth_year = year(gen);
        people.push_back(p);
    }

    const int CURRENT_YEAR = 2026;
    DoublyLinkedList<Person> young, oldList;
    for (auto it = people.begin(); it != people.end(); ++it) {
        int age = CURRENT_YEAR - (*it).birth_year;
        if (age < 20) young.push_back(*it);
        if (age > 30) oldList.push_back(*it);
    }

    int badYoung = 0, badOld = 0;
    for (auto it = young.begin(); it != young.end(); ++it)
        if (CURRENT_YEAR - (*it).birth_year >= 20) ++badYoung;
    for (auto it = oldList.begin(); it != oldList.end(); ++it)
        if (CURRENT_YEAR - (*it).birth_year <= 30) ++badOld;

    cout << "Тест 3 (структуры персон):\n";
    cout << "Общее количество людей: " << people.size() << "\n";
    cout << "Младше 20 лет: " << young.size() << " (ошибок: " << badYoung << ")\n";
    cout << "Старше 30 лет: " << oldList.size() << " (ошибок: " << badOld << ")\n\n";

    // Перемешивается
    people.shuffle();
    cout << "Перемешивание выполнено (первые 5):\n";
    size_t cnt = 0;
    for (auto it = people.begin(); it != people.end() && cnt < 5; ++it, ++cnt) {
        cout << (*it).surname << " ";
    }
    cout << "\n\n";

    // Сравнивается сортировка вставками
    vector<int> arr(1000);
    for (int& v : arr) v = intDist(gen);
    auto startVec = chrono::high_resolution_clock::now();
    // Сортировка вставками для вектора
    for (size_t i = 1; i < arr.size(); ++i) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
    double timeVec = chrono::duration<double>(chrono::high_resolution_clock::now() - startVec).count();

    DoublyLinkedList<int> listSort;
    for (int i = 0; i < 1000; ++i) listSort.push_back(intDist(gen));
    auto startList = chrono::high_resolution_clock::now();
    listSort.insertion_sort();
    double timeList = chrono::duration<double>(chrono::high_resolution_clock::now() - startList).count();

    cout << "В лабораторной работе 1 была сортировка вставками по варианту.\n";
    cout << "Сравнение сортировки (1000 элементов):\n";
    cout << "vector: " << fixed << setprecision(5) << timeVec << " сек\n";
    cout << "Список: " << fixed << setprecision(5) << timeList << " сек\n\n";

    // Интерактивное меню
    DoublyLinkedList<string> demo;
    cout << "Интерактивное меню:\n";
    interactiveMenu(demo);

    cout << "\nПрограмма успешно завершена!\n";
    return 0;
}