#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <clocale>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <ctime>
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
string categories[CATEGORY_COUNT] = {"Еда", "Транспорт", "Развлечения", "Учёба", "Прочее"};

vector<Operation> operations;
int nextId = 1;

const string DATA_FILE = "operations.csv";
const string BACKUP_FILE = "operations_backup.csv";
const string LOG_FILE = "history.txt";

void writeLog(string text) {
    ofstream file(LOG_FILE, ios::app);
    if (!file.is_open()) return;
    time_t now = time(0);
    tm* t = localtime(&now);
    char buf[30];
    strftime(buf, sizeof(buf), "%d.%m.%Y %H:%M:%S", t);
    file << "[" << buf << "] " << text << endl;
}

bool saveToFile(string filename) {
    ofstream file(filename);
    if (!file.is_open()) {
        cout << "Ошибка: не удалось записать файл " << filename << endl;
        return false;
    }
    file << fixed << setprecision(2);
    for (int i = 0; i < operations.size(); i++) {
        file << operations[i].id << ";" << operations[i].type << ";"
             << operations[i].amount << ";" << operations[i].category << ";"
             << operations[i].date << "\n";
    }
    return true;
}

int loadFromFile(string filename, vector<Operation>& result) {
    ifstream file(filename);
    if (!file.is_open()) return -1;

    result.clear();
    int badLines = 0;
    string line;
    while (getline(file, line)) {
        if (line == "") continue;
        stringstream ss(line);
        string p1, p2, p3, p4, p5;
        getline(ss, p1, ';');
        getline(ss, p2, ';');
        getline(ss, p3, ';');
        getline(ss, p4, ';');
        getline(ss, p5);
        if (!p5.empty() && p5.back() == '\r') p5.pop_back();

        bool ok = true;
        Operation op;
        try {
            op.id = stoi(p1);
            op.type = stoi(p2);
            op.amount = stod(p3);
            op.category = stoi(p4);
            op.date = p5;
        } catch (...) {
            ok = false;
        }

        if (ok) {
            if (op.id < 1 || op.type < 1 || op.type > 2 || op.amount <= 0 ||
                op.category < 1 || op.category > CATEGORY_COUNT || op.date == "") {
                ok = false;
            }
            for (int i = 0; i < result.size(); i++) {
                if (result[i].id == op.id) ok = false;
            }
        }

        if (ok) result.push_back(op);
        else badLines++;
    }
    return badLines;
}

void updateNextId() {
    nextId = 1;
    for (int i = 0; i < operations.size(); i++) {
        if (operations[i].id >= nextId) nextId = operations[i].id + 1;
    }
}

void loadData() {
    int bad = loadFromFile(DATA_FILE, operations);
    if (bad == -1) {
        cout << "Файл данных не найден, создана пустая база\n";
        saveToFile(DATA_FILE);
    } else {
        cout << "Загружено записей: " << operations.size() << endl;
        if (bad > 0) cout << "Пропущено повреждённых строк: " << bad << endl;
    }
    updateNextId();
}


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
        } else if (x < minValue || x > maxValue) {
            cin.ignore(10000, '\n');
            cout << "Ошибка: число должно быть от " << minValue << " до " << maxValue << "\n";
        } else {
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
        } else if (x <= 0) {
            cin.ignore(10000, '\n');
            cout << "Ошибка: сумма должна быть больше 0\n";
        } else {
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
        if (d == "") {
            cout << "Ошибка: дата не может быть пустой\n";
        } else if (d.find(';') != string::npos) {
            cout << "Ошибка: в дате нельзя использовать символ ;\n";
        } else {
            return d;
        }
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
    saveToFile(DATA_FILE);
    writeLog("Добавлена операция ID " + to_string(op.id) + " (" + typeName(op.type) +
             ", " + categories[op.category - 1] + ", " + op.date + ")");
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
    } else if (mode == 2) {
        int cat = chooseCategory();
        for (int i = 0; i < operations.size(); i++) {
            if (operations[i].category == cat) {
                printOperation(operations[i]);
                found = true;
            }
        }
    } else {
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
    saveToFile(DATA_FILE);
    writeLog("Изменена операция ID " + to_string(id));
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
    saveToFile(DATA_FILE);
    writeLog("Удалена операция ID " + to_string(id));
    cout << "Операция удалена\n";
}

void showStats() {
    if (operations.empty()) {
        cout << "Нет данных для статистики\n";
        return;
    }
    double income = 0;
    double expense = 0;
    double byCategory[CATEGORY_COUNT] = {0, 0, 0, 0, 0};

    for (int i = 0; i < operations.size(); i++) {
        if (operations[i].type == 1) {
            income += operations[i].amount;
        } else {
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

void createBackup() {
    if (saveToFile(BACKUP_FILE)) {
        cout << "Резервная копия создана: " << BACKUP_FILE << endl;
        writeLog("Создана резервная копия");
    }
}

void restoreBackup() {
    vector<Operation> temp;
    int bad = loadFromFile(BACKUP_FILE, temp);
    if (bad == -1) {
        cout << "Резервная копия не найдена\n";
        return;
    }
    int answer = readInt("Текущие данные будут заменены. Продолжить? (1 - да, 0 - нет): ", 0, 1);
    if (answer == 0) {
        cout << "Отменено\n";
        return;
    }
    operations = temp;
    updateNextId();
    saveToFile(DATA_FILE);
    cout << "Восстановлено записей: " << operations.size() << endl;
    if (bad > 0) cout << "Пропущено повреждённых строк: " << bad << endl;
    writeLog("Данные восстановлены из резервной копии");
}

void addTestOne(int type, double amount, int category, string date) {
    Operation op;
    op.id = nextId;
    nextId++;
    op.type = type;
    op.amount = amount;
    op.category = category;
    op.date = date;
    operations.push_back(op);
    writeLog("Добавлена операция ID " + to_string(op.id) + " (тестовая)");
}

void addTestData() {
    if (operations.size() + 10 > MAX_OPERATIONS) {
        cout << "Не хватает места для 10 тестовых записей\n";
        return;
    }
    addTestOne(1, 15000, 5, "01.12.2026");
    addTestOne(2, 450, 1, "02.12.2026");
    addTestOne(2, 120, 2, "02.12.2026");
    addTestOne(2, 800, 3, "03.12.2026");
    addTestOne(2, 1500, 4, "04.12.2026");
    addTestOne(1, 3000, 5, "05.12.2026");
    addTestOne(2, 350, 1, "06.12.2026");
    addTestOne(2, 90, 2, "07.12.2026");
    addTestOne(2, 600, 3, "08.12.2026");
    addTestOne(2, 250, 5, "09.12.2026");
    saveToFile(DATA_FILE);
    cout << "Добавлено 10 тестовых записей\n";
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
    cout << "  7. Создать резервную копию\n";
    cout << "  8. Восстановить из копии\n";
    cout << "  9. Добавить тестовые данные\n";
    cout << "  0. Выход\n";
    cout << "----------------------------------------\n";
}

int main() {
    setlocale(LC_ALL, "Russian");
    loadData();

    int choice;
    do {
        showMenu();
        choice = readInt("Ваш выбор: ", 0, 9);

        switch (choice) {
            case 1: addOperation(); break;
            case 2: showAll(); break;
            case 3: findOperation(); break;
            case 4: editOperation(); break;
            case 5: deleteOperation(); break;
            case 6: showStats(); break;
            case 7: createBackup(); break;
            case 8: restoreBackup(); break;
            case 9: addTestData(); break;
            case 0: cout << "До свидания!\n"; break;
        }
    } while (choice != 0);

    return 0;
}
