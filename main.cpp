#include <iostream>
#include <vector>
#include <string>

using namespace std;

// --- Класс участника ---
class UCH {
public:
    string name;
    int age;

    UCH(string n = "", int a = 0) : name(n), age(a) {}
};

// --- Класс день рождения ---
class DR {
private:
    vector<UCH> participants;
    int partyNumber;

public:
    DR() {
        partyNumber = 1;
    }

    // Метод добавления участника
    void addUCH(const UCH& p) {
        participants.push_back(p);
        cout << p.name << " добавлен(а)!\n";
    }
    // Просмотр всех участников
    void showUCHs() {
        if (participants.empty()) {
            cout << "Нет зарегистрированных участников.\n";
            return;
        }
        cout << "\nСписок участников:\n";
        for (int i = 0; i < participants.size(); i++) {
            cout << i + 1 << ". " << participants[i].name
                 << ", " << participants[i].age << " лет\n";
        }
    }
};

//--- Класс управления программой ---
class UP {
private:
    DR birthday;

public:
    void run() {
        bool running = true;
        while (running) {
            cout << "\nМеню управления:\n";
            cout << "1. Добавить участника\n";
            cout << "2. Показать всех участников\n";
            cout << "3. Выйти из программы\n";
            cout << "Выберите действие: ";

            int choice;
            cin >> choice;

            switch (choice) {
                case 1: {
                    cin.ignore();
                    string name;
                    int age;
                    cout << "Введите имя участника: ";
                    getline(cin, name);
                    cout << "Введите возраст участника: ";
                    cin >> age;
                    birthday.addUCH(UCH(name, age));
                    break;
                }
                case 2:
                    birthday.showUCHs();
                    break;
                case 3:
                    cout << "Выход из программы.\n";
                    running = false;
                    break;
                default:
                    cout << "Неверный выбор.\n";
            }
        }
    }
};

int main() {
    system("chcp 1251");
    cout << "=== Система учета участников вечеринки ===\n";
    UP manager;
    manager.run();
    return 0;
}
