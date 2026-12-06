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