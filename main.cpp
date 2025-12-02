#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <cstdlib>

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

    // Загрузка последнего номера вечеринки
    int loadLastPartyNumber() {
        ifstream file("lastParty.txt");
        int num = 0;
        if (file >> num) return num;
        return 0;
    }

    // Сохранение номера вечеринки
    void saveLastPartyNumber() {
        ofstream file("lastParty.txt");
        file << partyNumber;
    }

public:
    DR() {
        partyNumber = loadLastPartyNumber() + 1;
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
    // Сохранение в файл
    void saveToFile() {
        string fileName = "birthday_" + to_string(partyNumber) + ".txt";
        ofstream file(fileName);
        file << "Вечеринка №" << partyNumber << endl;
        file << "---------------------------\n";
        for (auto &p : participants) {
            file << p.name << ", " << p.age << " лет\n";
        }
        file.close();
        saveLastPartyNumber();
        cout << "\nДанные сохранены в файл " << fileName << endl;
    }
};

//--- Класс управления программой ---
class UP {
private:
    DR birthday;

     // Очистка консоли
    void clearConsole() {
#ifdef _WIN32
        system("cls");
#else
        system("clear");
#endif
    }

public:
    void run() {
        bool running = true;
        while (running) {
            cout << "\nМеню управления:\n";
            cout << "1. Добавить участника\n";
            cout << "2. Показать всех участников\n";
            cout << "3. Сохранить и выйти\n";
            cout << "4. Выйти без сохранения\n";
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
                    birthday.saveToFile();
                    running = false;
                    break;
                case 4:
                    cout << "Выход без сохранения.\n";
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
