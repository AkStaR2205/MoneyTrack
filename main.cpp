#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <clocale>
using namespace std;

struct Operation {
    int id;
    int type;
    double amount;
    int category;
    string date;
};

const int MAX_OPERATIONS = 100;
const int CATEGORY_COUNT = 5;
string categories[CATEGORY_COUNT] = { "Еда", "Транспорт", "Развлечения", "Учёба", "Прочее" };

vector<Operation> operations;
int nextId = 1;


int readInt(string text, int minValue, int maxValue) {
    int x;
    while (true) {
        cout << text;
        cin >> x;
        if (cin.eof()) exit(0);
        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Ошибка: нужно ввести число\n";
        }
        else if (x < minValue || x > maxValue) {
            cin.ignore(10000, '\n');
            cout << "Ошибка: число должно быть от " << minValue << " до " << maxValue << "\n";
        }
        else {
            cin.ignore(10000, '\n');
            return x;
        }
    }
}

double readAmount() {
    double x;
    while (true) {
        cout << "Сумма: ";
        cin >> x;
        if (cin.eof()) exit(0);
        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Ошибка: нужно ввести число\n";
        }
        else if (x <= 0) {
            cin.ignore(10000, '\n');
            cout << "Ошибка: сумма должна быть больше 0\n";
        }
        else {
            cin.ignore(10000, '\n');
            return x;
        }
    }
}

string readDate() {
    string d;
    while (true) {
        cout << "Дата (например 26.11.2026): ";
        getline(cin, d);
        if (cin.eof()) exit(0);
        if (d != "") return d;
        cout << "Ошибка: дата не может быть пустой\n";
    }
}

int chooseCategory() {
    cout << "Категории:\n";
    for (int i = 0; i < CATEGORY_COUNT; i++) {
        cout << "  " << i + 1 << ". " << categories[i] << endl;
    }
    return readInt("Выберите категорию: ", 1, CATEGORY_COUNT);
}


string typeName(int type) {
    if (type == 1) return "Доход";
    return "Расход";
}

void printOperation(Operation op) {
    cout << "ID " << op.id << " | " << typeName(op.type) << " | "
        << op.amount << " | " << categories[op.category - 1] << " | "
        << op.date << endl;
}

int findIndexById(int id) {
    for (int i = 0; i < operations.size(); i++) {
        if (operations[i].id == id) return i;
    }
    return -1;
}


void addOperation() {
    if (operations.size() >= MAX_OPERATIONS) {
        cout << "Достигнут лимит операций (" << MAX_OPERATIONS << ")\n";
        return;
    }
    Operation op;
    op.id = nextId;
    nextId++;
    op.type = readInt("Тип (1 - доход, 2 - расход): ", 1, 2);
    op.amount = readAmount();
    op.category = chooseCategory();
    op.date = readDate();
    operations.push_back(op);
    cout << "Операция добавлена, ID = " << op.id << endl;
}

void showAll() {
    if (operations.empty()) {
        cout << "Список операций пуст\n";
        return;
    }
    for (int i = 0; i < operations.size(); i++) {
        printOperation(operations[i]);
    }
}

void findOperation() {
    cout << "Искать по: 1 - ID, 2 - категории, 3 - дате\n";
    int mode = readInt("Ваш выбор: ", 1, 3);
    bool found = false;

    if (mode == 1) {
        int id = readInt("Введите ID: ", 1, 1000000);
        int index = findIndexById(id);
        if (index != -1) {
            printOperation(operations[index]);
            found = true;
        }
    }
    else if (mode == 2) {
        int cat = chooseCategory();
        for (int i = 0; i < operations.size(); i++) {
            if (operations[i].category == cat) {
                printOperation(operations[i]);
                found = true;
            }
        }
    }
    else {
        string date = readDate();
        for (int i = 0; i < operations.size(); i++) {
            if (operations[i].date == date) {
                printOperation(operations[i]);
                found = true;
            }
        }
    }

    if (!found) cout << "Не найдено\n";
}

void editOperation() {
    int id = readInt("Введите ID операции для изменения: ", 1, 1000000);
    int index = findIndexById(id);
    if (index == -1) {
        cout << "Операция не найдена\n";
        return;
    }
    cout << "Сейчас: ";
    printOperation(operations[index]);
    cout << "Введите новые данные:\n";
    operations[index].type = readInt("Тип (1 - доход, 2 - расход): ", 1, 2);
    operations[index].amount = readAmount();
    operations[index].category = chooseCategory();
    operations[index].date = readDate();
    cout << "Операция изменена\n";
}

void deleteOperation() {
    int id = readInt("Введите ID операции для удаления: ", 1, 1000000);
    int index = findIndexById(id);
    if (index == -1) {
        cout << "Операция не найдена\n";
        return;
    }
    operations.erase(operations.begin() + index);
    cout << "Операция удалена\n";
}

void showStats() {
    if (operations.empty()) {
        cout << "Нет данных для статистики\n";
        return;
    }
    double income = 0;
    double expense = 0;
    double byCategory[CATEGORY_COUNT] = { 0, 0, 0, 0, 0 };

    for (int i = 0; i < operations.size(); i++) {
        if (operations[i].type == 1) {
            income += operations[i].amount;
        }
        else {
            expense += operations[i].amount;
            byCategory[operations[i].category - 1] += operations[i].amount;
        }
    }

    cout << "Всего операций: " << operations.size() << endl;
    cout << "Доходы: " << income << endl;
    cout << "Расходы: " << expense << endl;
    cout << "Баланс: " << income - expense << endl;
    cout << "Расходы по категориям:\n";
    for (int i = 0; i < CATEGORY_COUNT; i++) {
        cout << "  " << categories[i] << ": " << byCategory[i] << endl;
    }
}

void showMenu() {
    cout << "\n========================================\n";
    cout << "          MoneyTrack v1.0\n";
    cout << "     Учёт доходов и расходов\n";
    cout << "========================================\n";
    cout << "  1. Добавить операцию\n";
    cout << "  2. Показать все операции\n";
    cout << "  3. Найти операцию\n";
    cout << "  4. Изменить операцию\n";
    cout << "  5. Удалить операцию\n";
    cout << "  6. Статистика и баланс\n";
    cout << "  0. Выход\n";
    cout << "----------------------------------------\n";
}

int main() {
    setlocale(LC_ALL, "Russian");

    int choice;
    do {
        showMenu();
        choice = readInt("Ваш выбор: ", 0, 6);

        switch (choice) {
        case 1: addOperation(); break;
        case 2: showAll(); break;
        case 3: findOperation(); break;
        case 4: editOperation(); break;
        case 5: deleteOperation(); break;
        case 6: showStats(); break;
        case 0: cout << "выход...\n"; break;
        }
    } while (choice != 0);

    return 0;
}
