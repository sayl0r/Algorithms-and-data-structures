#include <iostream>
#include <vector>
#include <memory>
#include <fstream>
#include <string>
#include <algorithm>
#include <sstream>
#include <windows.h>

using namespace std;

// ПАТТЕРН СТРАТЕГИЯ: Типы напоминаний
class ReminderStrategy {
public:
    virtual void remind(const string& eventName, const string& time) const = 0;
    virtual ~ReminderStrategy() = default;
};

class EmailReminder : public ReminderStrategy {
public:
    void remind(const string& eventName, const string& time) const override {
        cout << "[EMAIL] Напоминание: Событие '" << eventName << "' начнется в " << time << "\n";
    }
};

class PopupReminder : public ReminderStrategy {
public:
    void remind(const string& eventName, const string& time) const override {
        cout << "[POPUP] Внимание! '" << eventName << "' в " << time << "\n";
    }
};

// БАЗОВЫЙ АБСТРАКТНЫЙ КЛАСС: Событие
class Event {
protected:
    string name;
    string date;
    string time;
    unique_ptr<ReminderStrategy> reminder;

public:
    Event(const string& n, const string& d, const string& t, ReminderStrategy* r)
        : name(n), date(d), time(t), reminder(r) {}

    virtual ~Event() = default;

    virtual void display() const = 0;

    void triggerReminder() const {
        if (reminder) reminder->remind(name, time);
    }

    string getName() const { return name; }
    string getDate() const { return date; }
    string getTime() const { return time; }
    string getType() const { return typeid(*this).name(); }
};


// ПРОИЗВОДНЫЕ КЛАССЫ
class Meeting : public Event {
    string location;
public:
    Meeting(const string& n, const string& d, const string& t, ReminderStrategy* r, const string& loc)
        : Event(n, d, t, r), location(loc) {}

    void display() const override {
        cout << "Встреча: " << name << " | " << date << " " << time << " | Место: " << location << "\n";
    }
};

class Deadline : public Event {
    string taskDescription;
public:
    Deadline(const string& n, const string& d, const string& t, ReminderStrategy* r, const string& desc)
        : Event(n, d, t, r), taskDescription(desc) {}

    void display() const override {
        cout << "Дедлайн: " << name << " | " << date << " " << time << " | Задача: " << taskDescription << "\n";
    }
};

// СИСТЕМА УПРАВЛЕНИЯ РАСПИСАНИЕМ
class ScheduleManager {
    vector<unique_ptr<Event>> events;

public:
    void addEvent(unique_ptr<Event> event) {
        events.push_back(move(event));
    }

    void showAll() const {
        cout << "\n=== Расписание ===\n";
        if (events.empty()) cout << "Событий нет.\n";
        for (const auto& e : events) {
            e->display();
        }
    }

    void triggerAllReminders() const {
        cout << "\n=== Отправка напоминаний ===\n";
        for (const auto& e : events) {
            e->triggerReminder();
        }
    }

    // Сериализация (упрощенная)
    void saveToFile(const string& filename) const {
        ofstream out(filename);
        if (!out) { cout << "Ошибка сохранения!\n"; return; }
        for (const auto& e : events) {
            out << e->getType() << "|" << e->getName() << "|" << e->getDate() << "|" << e->getTime() << "\n";
        }
        out.close();
        cout << "Сохранено в " << filename << "\n";
    }
};

// МЕНЮ
int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    ScheduleManager manager;
    
    // Добавим тестовые данные
    manager.addEvent(make_unique<Meeting>("Совещание", "2026-12-10", "10:00", new EmailReminder(), "Кабинет 404"));
    manager.addEvent(make_unique<Deadline>("Сдать лабу", "2026-12-15", "23:59", new PopupReminder(), "Написать код на C++"));

    int choice;
    do {
        cout << "\n--- МЕНЮ ---\n";
        cout << "1. Показать расписание\n";
        cout << "2. Отправить напоминания\n";
        cout << "3. Сохранить в файл\n";
        cout << "0. Выход\n";
        cout << "Выбор: ";
        cin >> choice;

        switch (choice) {
            case 1: manager.showAll(); break;
            case 2: manager.triggerAllReminders(); break;
            case 3: manager.saveToFile("schedule.txt"); break;
            case 0: cout << "Выход...\n"; break;
            default: cout << "Неверный ввод!\n";
        }
    } while (choice != 0);

    return 0;
}