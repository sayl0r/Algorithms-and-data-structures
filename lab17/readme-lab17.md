# Лабораторная работа №17: Реализация мини-проекта (Вариант 12: Еда)

**Студент:** Слукин Юрий Алексеевич
**Группа:** ПИЖ-6-о-25-2
**Технология:** C++
**Вариант:** 12 (Тема: Еда)

## Содержание
- [Лабораторная работа №17: Реализация мини-проекта (Вариант 12: Еда)](#лабораторная-работа-17-реализация-мини-проекта-вариант-12-еда)
  - [Содержание](#содержание)
  - [Цель работы](#цель-работы)
  - [Постановка задачи](#постановка-задачи)
  - [Функциональные требования](#функциональные-требования)
  - [Обработка исключений](#обработка-исключений)
  - [Листинг программы](#листинг-программы)
  - [Контрольные вопросы](#контрольные-вопросы)
  - [Вывод](#вывод)

## Цель работы

Завершить разработку мини-проекта, реализовать алгоритмы STL (сортировка, поиск), механизм сериализации и обработки исключений, а также создать удобный консольный интерфейс.

## Постановка задачи

Согласно 12 варианту (тема «Еда»), необходимо разработать иерархию классов продуктов питания:
1.  Базовый класс `Food` (название, калории, цена, вес).
2.  Наследники: `Fruit` (Фрукт), `Vegetable` (Овощ), `Meat` (Мясо).
3.  Реализовать хранение в `std::vector`, сортировку по разным критериям (калории, цена, вес), поиск (по названию и типу).
4.  Сохранять и загружать данные из текстового файла.
5.  Обрабатывать ошибки ввода и файловые ошибки с помощью `try-catch-throw`.

## Функциональные требования

1.  **Иерархия классов:** `Food` (абстрактный) + 3 производных класса.
2.  **Виртуальные методы:** `display()`, `getType()`, `save()`.
3.  **Контейнер STL:** `std::vector<std::unique_ptr<Food>>` для хранения.
4.  **Сортировка:** По калориям и по цене (с использованием `std::sort` и лямбда-выражений).
5.  **Поиск:** По названию (частичное совпадение) и по типу продукта.
6.  **Сериализация:** Текстовый формат. Сохранение типа объекта для полиморфной загрузки.
7.  **Меню:** Интерактивное управление через консоль.

## Обработка исключений

1.  **Ошибка ввода числа:** `std::invalid_argument` (если пользователь вводит буквы вместо цифр).
2.  **Неверный пункт меню:** `std::out_of_range`.
3.  **Ошибка работы с файлом:** `std::runtime_error`.
4.  **Пустой список:** `std::logic_error` (попытка вывода/сортировки пустого списка).
5.  **Продукт не найден:** `std::out_of_range` при поиске.
6.  **Отрицательные значения:** `std::out_of_range` при вводе веса/цены/калорий.

## Листинг программы

```cpp
#include <iostream>
#include <vector>
#include <memory>
#include <fstream>
#include <string>
#include <algorithm>
#include <stdexcept>
#include <sstream>
#include <iomanip>

using namespace std;

// БАЗОВЫЙ АБСТРАКТНЫЙ КЛАСС: Еда (Food)
class Food {
protected:
    // Защищенные поля, доступные наследникам
    string name;      // Название продукта
    double calories;  // Калорийность (ккал)
    double price;     // Цена (руб)
    double weight;    // Вес (кг)

public:
    // Конструктор с проверкой на корректность данных
    Food(string n, double cal, double p, double w) 
        : name(n), calories(cal), price(p), weight(w) {
        if (name.empty()) throw invalid_argument("Название не может быть пустым!");
        if (cal < 0 || p < 0 || w < 0) throw out_of_range("Значения не могут быть отрицательными!");
    }

    // Виртуальный деструктор (обязателен для полиморфизма)
    virtual ~Food() = default;

    // Чисто виртуальные методы (делают класс абстрактным)
    virtual void display() const = 0;              // Вывод информации
    virtual string getType() const = 0;            // Получение типа (Фрукт/Овощ/Мясо)
    virtual void save(ofstream& out) const = 0;    // Сохранение в файл

    // Геттеры для сортировки и поиска
    double getCalories() const { return calories; }
    double getPrice() const { return price; }
    double getWeight() const { return weight; }
    string getName() const { return name; }
};

// ПРОИЗВОДНЫЕ КЛАССЫ

// Класс Фрукт
class Fruit : public Food {
public:
    Fruit(string n, double cal, double p, double w) : Food(n, cal, p, w) {}

    void display() const override {
        // setw() выравнивает столбцы для красивого вывода
        cout << "[Фрукт] " << left << setw(15) << name 
             << " | Калории: " << setw(5) << calories 
             << " | Цена: " << setw(6) << price 
             << " | Вес: " << weight << " кг\n";
    }

    string getType() const override { return "Фрукт"; }

    void save(ofstream& out) const override {
        out << "Fruit\n" << name << "\n" << calories << "\n" << price << "\n" << weight << "\n";
    }
};

// Класс Овощ
class Vegetable : public Food {
public:
    Vegetable(string n, double cal, double p, double w) : Food(n, cal, p, w) {}

    void display() const override {
        cout << "[Овощ]  " << left << setw(15) << name 
             << " | Калории: " << setw(5) << calories 
             << " | Цена: " << setw(6) << price 
             << " | Вес: " << weight << " кг\n";
    }

    string getType() const override { return "Овощ"; }

    void save(ofstream& out) const override {
        out << "Vegetable\n" << name << "\n" << calories << "\n" << price << "\n" << weight << "\n";
    }
};

// Класс Мясо
class Meat : public Food {
public:
    Meat(string n, double cal, double p, double w) : Food(n, cal, p, w) {}

    void display() const override {
        cout << "[Мясо]  " << left << setw(15) << name 
             << " | Калории: " << setw(5) << calories 
             << " | Цена: " << setw(6) << price 
             << " | Вес: " << weight << " кг\n";
    }

    string getType() const override { return "Мясо"; }

    void save(ofstream& out) const override {
        out << "Meat\n" << name << "\n" << calories << "\n" << price << "\n" << weight << "\n";
    }
};

// МЕНЕДЖЕР ПРОДУКТОВ (Контейнер STL)
class FoodManager {
    // Вектор умных указателей на базовый класс (полиморфизм)
    vector<unique_ptr<Food>> foods;

public:
    // Добавление продукта (передача владения через move)
    void addFood(unique_ptr<Food> food) {
        foods.push_back(move(food));
    }

    // Вывод всех продуктов
    void showAll() const {
        if (foods.empty()) throw logic_error("Список продуктов пуст!");
        cout << "\n=== Список продуктов ===\n";
        for (const auto& f : foods) f->display(); // Вызовется переопределенный метод наследника
    }

    // Сортировка по калориям (по возрастанию)
    void sortByCalories() {
        if (foods.empty()) throw logic_error("Нечего сортировать!");
        // Лямбда-выражение для сравнения калорий
        sort(foods.begin(), foods.end(), [](const unique_ptr<Food>& a, const unique_ptr<Food>& b) {
            return a->getCalories() < b->getCalories();
        });
        cout << "Отсортировано по калориям (по возрастанию).\n";
    }

    // Сортировка по цене (по возрастанию)
    void sortByPrice() {
        if (foods.empty()) throw logic_error("Нечего сортировать!");
        sort(foods.begin(), foods.end(), [](const unique_ptr<Food>& a, const unique_ptr<Food>& b) {
            return a->getPrice() < b->getPrice();
        });
        cout << "Отсортировано по цене (по возрастанию).\n";
    }

    // Поиск по названию (частичное совпадение)
    void findByName(const string& searchName) const {
        bool found = false;
        for (const auto& f : foods) {
            // Метод find возвращает npos, если подстрока не найдена
            if (f->getName().find(searchName) != string::npos) {
                f->display();
                found = true;
            }
        }
        if (!found) throw out_of_range("Продукт с таким названием не найден.");
    }

    // Поиск по типу (Фрукт, Овощ, Мясо)
    void findByType(const string& searchType) const {
        bool found = false;
        for (const auto& f : foods) {
            if (f->getType() == searchType) {
                f->display();
                found = true;
            }
        }
        if (!found) throw out_of_range("Продуктов такого типа не найдено.");
    }

    // Сохранение в текстовый файл
    void saveToFile(const string& filename) const {
        ofstream out(filename);
        if (!out.is_open()) throw runtime_error("Ошибка открытия файла для записи!");
        
        out << foods.size() << "\n"; // Сначала пишем количество
        for (const auto& f : foods) f->save(out); // Затем каждый продукт
        out.close();
    }

    // Загрузка из текстового файла
    void loadFromFile(const string& filename) {
        ifstream in(filename);
        if (!in.is_open()) throw runtime_error("Ошибка открытия файла для чтения!");

        int count;
        in >> count; // Считываем количество
        in.ignore(); // Пропускаем символ перевода строки

        foods.clear(); // Очищаем текущий список

        for (int i = 0; i < count; ++i) {
            string type, name;
            double cal, price, weight;
            
            getline(in, type); // Тип (Fruit, Vegetable, Meat)
            getline(in, name); // Название
            in >> cal >> price >> weight;
            in.ignore();

            // Восстанавливаем нужный класс по строке типа
            if (type == "Fruit") foods.push_back(make_unique<Fruit>(name, cal, price, weight));
            else if (type == "Vegetable") foods.push_back(make_unique<Vegetable>(name, cal, price, weight));
            else if (type == "Meat") foods.push_back(make_unique<Meat>(name, cal, price, weight));
        }
    }
};

// Вспомогательная функция для безопасного ввода чисел
int getIntInput() {
    int val;
    cin >> val;
    if (cin.fail()) { // Если ввели не число
        cin.clear();
        cin.ignore(32767, '\n');
        throw invalid_argument("Ожидалось число!");
    }
    cin.ignore();
    return val;
}


// ИНТЕРАКТИВНОЕ МЕНЮ
int main() {
    FoodManager manager;
    string filename = "food_data.txt";

    // Добавим пару тестовых продуктов при старте
    try {
        manager.addFood(make_unique<Fruit>("Яблоко", 52, 50, 0.2));
        manager.addFood(make_unique<Meat>("Говядина", 250, 800, 1.0));
    } catch (const exception& e) {
        cerr << "Ошибка инициализации: " << e.what() << "\n";
    }

    while (true) {
        cout << "\n--- МЕНЮ (Управление едой) ---\n";
        cout << "1. Показать все продукты\n";
        cout << "2. Добавить Фрукт\n";
        cout << "3. Добавить Овощ\n";
        cout << "4. Добавить Мясо\n";
        cout << "5. Сортировать по калориям\n";
        cout << "6. Сортировать по цене\n";
        cout << "7. Найти по названию\n";
        cout << "8. Найти по типу (Фрукт/Овощ/Мясо)\n";
        cout << "9. Сохранить в файл\n";
        cout << "10. Загрузить из файла\n";
        cout << "0. Выход\n";
        cout << "Выбор: ";

        // Блок try-catch для обработки всех ошибок
        try {
            int choice = getIntInput();
            if (choice == 0) break;

            if (choice == 1) {
                manager.showAll();
            } 
            else if (choice >= 2 && choice <= 4) {
                string n;
                double cal, p, w;
                cout << "Название: "; getline(cin, n);
                cout << "Калории: "; cin >> cal;
                cout << "Цена: "; cin >> p;
                cout << "Вес (кг): "; cin >> w;
                cin.ignore(); // Очищаем буфер после ввода чисел

                if (choice == 2) manager.addFood(make_unique<Fruit>(n, cal, p, w));
                else if (choice == 3) manager.addFood(make_unique<Vegetable>(n, cal, p, w));
                else if (choice == 4) manager.addFood(make_unique<Meat>(n, cal, p, w));
                cout << "Добавлено!\n";
            }
            else if (choice == 5) manager.sortByCalories();
            else if (choice == 6) manager.sortByPrice();
            else if (choice == 7) {
                string n;
                cout << "Введите название: "; getline(cin, n);
                manager.findByName(n);
            }
            else if (choice == 8) {
                string t;
                cout << "Введите тип (Фрукт/Овощ/Мясо): "; getline(cin, t);
                manager.findByType(t);
            }
            else if (choice == 9) {
                manager.saveToFile(filename); 
                cout << "Сохранено в " << filename << "\n";
            }
            else if (choice == 10) {
                manager.loadFromFile(filename); 
                cout << "Загружено из " << filename << "\n";
            }
            else {
                // Если ввели число, которого нет в меню
                throw out_of_range("Нет такого пункта меню!");
            }
        } 
        // Ловим наши собственные и стандартные исключения
        catch (const exception& e) {
            cerr << "[ОШИБКА] " << e.what() << "\n";
        }
    }

    return 0;
}
```

## Контрольные вопросы

1. **Что такое сериализация? Для чего она нужна?**
   Сериализация — это процесс преобразования состояния объекта в форму, пригодную для хранения (например, в файл) или передачи по сети. Она нужна для сохранения данных между запусками программы, передачи объектов и обмена данными между разными программами.

2. **Какие способы сериализации в C++ вы знаете?**
   Текстовый (CSV, JSON, XML), бинарный (прямая запись памяти объекта), а также с использованием сторонних библиотек (Boost.Serialization, Protobuf, nlohmann/json).

3. **В чём преимущества и недостатки текстовой сериализации?**
   *Преимущества:* Высокая читаемость (файл можно открыть и прочитать), платформонезависимость.
   *Недостатки:* Больший размер файла, медленная скорость работы, требуется ручной парсинг при загрузке.

4. **В чём преимущества и недостатки бинарной сериализации?**
   *Преимущества:* Высокая скорость, компактный размер файла.
   *Недостатки:* Файл нечитаем для человека, привязка к архитектуре (размеры типов, порядок байтов) и версии программы.

5. **Что такое исключение? Для чего нужен механизм исключений?**
   Исключение — это событие, нарушающее нормальный ход программы. Механизм исключений нужен для отделения кода обработки ошибок от основной логики, чтобы программа не завершалась аварийно, а могла корректно среагировать на проблему.

6. **Какие конструкции используются для работы с исключениями (try, catch, throw)?**
   `try` — блок кода, где может возникнуть ошибка. `throw` — генерация исключения. `catch` — блок перехвата и обработки исключения.

7. **В чём разница между `catch (const std::exception& e)` и `catch (...)`?**
   `catch (const std::exception& e)` перехватывает только те исключения, которые являются наследниками `std::exception` (стандартные и пользовательские). `catch (...)` перехватывает абсолютно любые исключения (даже те, что не являются классами).

8. **Какие стандартные классы исключений вы знаете?**
   `std::exception` (базовый), `std::runtime_error` (ошибки выполнения), `std::logic_error` (логические ошибки), `std::out_of_range` (выход за границы), `std::invalid_argument` (неверный аргумент), `std::bad_alloc` (ошибка памяти).

9. **Как создать собственный класс исключения?**
   Нужно создать класс, который наследуется от `std::exception` (или его наследников), переопределить метод `what()` для возврата сообщения об ошибке, и затем использовать его в `throw`.

10. **Почему деструкторы не должны выбрасывать исключения?**
    Если исключение выброшено во время раскрутки стека (когда уже обрабатывается другое исключение), это приведет к вызову `std::terminate()` и аварийному завершению программы.

11. **Как обрабатывать ошибки ввода данных пользователем с помощью исключений?**
    Нужно проверять состояние потока (`std::cin.fail()`). Если ввод некорректен (например, буква вместо числа), нужно очистить поток (`cin.clear()`), удалить мусор из буфера (`cin.ignore()`) и выбросить `std::invalid_argument`.

12. **Как обрабатывать ошибки при работе с файлами с помощью исключений?**
    После попытки открытия файла проверять `is_open()`. Если файл не открыт — выбрасывать `std::runtime_error` (для ошибок чтения/записи) или `std::logic_error`. Ловить эти исключения в `main` и выводить сообщение.

13. **Что такое RAII? Как он связан с исключениями?**
    RAII (Resource Acquisition Is Initialization) — это идиома, при которой захват ресурса происходит в конструкторе, а освобождение — в деструкторе. Это гарантирует освобождение ресурсов (памяти, файлов) даже при возникновении исключений, так как деструкторы вызываются автоматически при раскрутке стека.

14. **Как обрабатывать ошибки выделения памяти (std::bad_alloc)?**
    Использовать конструкцию `try-catch`, где в `try` выполняется `new`, а в `catch (const std::bad_alloc& e)` выводится сообщение о нехватке памяти. Также можно использовать `std::nothrow` версию `new`.

15. **В каких ситуациях в вашем проекте используются исключения?**
    *   При вводе некорректных данных (буквы вместо цифр, отрицательные веса/цены) — `std::invalid_argument`, `std::out_of_range`.
    *   При попытке вывести или отсортировать пустой список — `std::logic_error`.
    *   При поиске элемента, которого нет — `std::out_of_range`.
    *   При ошибке открытия файла для сохранения/загрузки — `std::runtime_error`.

## Вывод

В ходе выполнения лабораторной работы был разработан мини-проект «Управление продуктами питания». Закреплены навыки работы с ООП (наследование, полиморфизм), STL-контейнерами и алгоритмами. Реализована обработка исключений, защищающая программу от сбоев, а также механизм сохранения данных в файл (сериализация).