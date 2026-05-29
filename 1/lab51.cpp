#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <iomanip>
#include "lab51.h"

using namespace std;

WarehouseConfig config;
vector<vector<vector<vector<Cell>>>> cells; // 4D массив ячеек: [зона][стеллаж][секция][полка]

// Преобразование адреса в строку (А1732)
string addressToString(const Address& addr) {
    string result;
    result += addr.zone;
    if (addr.rack < 10) result += "0";
    result += to_string(addr.rack);
    result += to_string(addr.section);
    result += to_string(addr.shelf);
    return result;
}

// Адрес из строки ( "А1732" -> Address)
Address addressFromString(const string& str) {
    Address addr;
    addr.zone = str[0];
    addr.rack = stoi(str.substr(1, 2));
    addr.section = stoi(str.substr(3, 1));
    addr.shelf = stoi(str.substr(4, 1));
    return addr;
}

// Получение индекса зоны по букве (A->0, B->1, C->2)
int getZoneIndex(char zone) {
    if (zone == 'A') return 0;
    if (zone == 'B') return 1;
    if (zone == 'C') return 2;
    return -1;
}

// Получение символа зоны по индексу (0->А, 1->B, 2->C)
char getZoneChar(int index) {
    if (index == 0) return 'A';
    if (index == 1) return 'B';
    return 'C';
}

// Проверка существует ли такая ячейка
bool isValidAddress(const Address& addr) {
    int zoneIdx = getZoneIndex(addr.zone);
    if (zoneIdx == -1) return false;
    if (addr.rack < 1 || addr.rack > config.racksPerZone) return false;
    if (addr.section < 1 || addr.section > config.sectionsPerRack) return false;
    if (addr.shelf < 1 || addr.shelf > config.shelvesPerSection) return false;
    return true;    // адрес корректен
}

// Получение указателя на ячейку по адресу (для прямого доступа)
Cell* getCell(const Address& addr) {
    int zoneIdx = getZoneIndex(addr.zone);
    if (zoneIdx == -1) return nullptr;
    if (addr.rack < 1 || addr.rack > config.racksPerZone) return nullptr;
    if (addr.section < 1 || addr.section > config.sectionsPerRack) return nullptr;
    if (addr.shelf < 1 || addr.shelf > config.shelvesPerSection) return nullptr;

    return &cells[zoneIdx][addr.rack - 1][addr.section - 1][addr.shelf - 1];     // Индексы в векторе с 0, а у людей с 1
}

// Склад (создание всех пустых ячеек)
void initWarehouse() {
    cells.resize(config.zoneCount); //3 зоны

    for (int z = 0; z < config.zoneCount; z++) {
        cells[z].resize(config.racksPerZone);  //20 стеллажей в зоне

        for (int r = 0; r < config.racksPerZone; r++) {  // 5 секций на стеллаже
            cells[z][r].resize(config.sectionsPerRack);

            for (int s = 0; s < config.sectionsPerRack; s++) {    // 2 полки в секции
                cells[z][r][s].resize(config.shelvesPerSection);

                for (int sh = 0; sh < config.shelvesPerSection; sh++) { //заполняем
                    cells[z][r][s][sh].address.zone = getZoneChar(z);
                    cells[z][r][s][sh].address.rack = r + 1;
                    cells[z][r][s][sh].address.section = s + 1;
                    cells[z][r][s][sh].address.shelf = sh + 1;
                    cells[z][r][s][sh].quantity = 0;     // изначально пусто
                    cells[z][r][s][sh].productName = "";
                }
            }
        }
    }
}

// Добавление товара в ячейку
bool addProduct(const string& productName, int quantity, const Address& addr) {
    if (quantity < 1 || quantity > 10) {
        cout << "Ошибка: количество должно быть от 1 до 10" << endl;
        return false;
    }
    Cell* cell = getCell(addr);     // Получаем ячейку по адресу
    if (cell == nullptr) {
        cout << "Ошибка: неверный адрес ячейки" << endl;
        return false;
    }
    // Проверка не занята ли другим товаром
    if (!cell->productName.empty() && cell->productName != productName) {
        cout << "Ошибка: ячейка " << addressToString(addr) << " занята товаром "
             << cell->productName << endl;
        return false;
    }

    if (cell->quantity + quantity > 10) {
        cout << "Ошибка: в ячейке " << addressToString(addr) << " недостаточно места. "
             << "Свободно: " << (10 - cell->quantity) << " ед." << endl;
        return false;
    }
    cell->productName = productName;
    cell->quantity += quantity;

    cout << "Успешно добавлено: " << productName << " " << quantity
         << " шт. в ячейку " << addressToString(addr) << endl;
    return true;
}

// Удаление товара из ячейки
bool removeProduct(const string& productName, int quantity, const Address& addr) {
    if (quantity < 1) {
        cout << "Ошибка: количество должно быть положительным" << endl;
        return false;
    }
    Cell* cell = getCell(addr); // Получаем ячейку по адресу
    if (cell == nullptr) {
        cout << "Ошибка: неверный адрес ячейки" << endl;
        return false;
    }
    if (cell->productName.empty()) {
        cout << "Ошибка: ячейка " << addressToString(addr) << " пуста" << endl;
        return false;
    }
    if (cell->productName != productName) {
        cout << "Ошибка: в ячейке " << addressToString(addr) << " находится товар "
             << cell->productName << endl;
        return false;
    }
    if (cell->quantity < quantity) {
        cout << "Ошибка: недостаточно товара. Доступно: " << cell->quantity << " шт." << endl;
        return false;
    }
    cell->quantity -= quantity;

    if (cell->quantity == 0) { // Если товар кончился, ячейка свободна
        cell->productName = "";
        cout << "Товар полностью удален. Ячейка " << addressToString(addr) << " свободна." << endl;
    } else {
        cout << "Удалено " << quantity << " шт. Осталось: " << cell->quantity << " шт." << endl;
    }
    return true;
}

// Подсчет общего количества единиц товара в зоне
int getZoneTotalUnits(int zoneIdx) {
    int total = 0;
    // Проходим по всем стеллажам, секциям и полкам зоны
    for (int r = 0; r < config.racksPerZone; r++) {
        for (int sec = 0; sec < config.sectionsPerRack; sec++) {
            for (int sh = 0; sh < config.shelvesPerSection; sh++) {
                total += cells[zoneIdx][r][sec][sh].quantity;
            }
        }
    }
    return total;
}

// Вывод информации о складе
void showInfo() {
    int totalUnits = 0;
    vector<int> zoneUnits(config.zoneCount);


    for (int z = 0; z < config.zoneCount; z++) { //статистика по каждой зоне
        zoneUnits[z] = getZoneTotalUnits(z);
        totalUnits += zoneUnits[z];
    }
    double totalPercent = (static_cast<double>(totalUnits) / config.maxCapacity) * 100;     // Загруженность %

    cout << "\n>>> INFO" << endl;
    cout << " Загруженность склада: " << fixed << setprecision(2) << totalPercent << " %" << endl;

    const char* zoneNames[] = {"A", "B", "C"};
    int zoneCapacity = config.maxCapacity / config.zoneCount;  // вместимость одной зоны = 2000

    for (int z = 0; z < config.zoneCount; z++) {
        double zonePercent = (static_cast<double>(zoneUnits[z]) / zoneCapacity) * 100;
        cout << " Загруженность зоны " << zoneNames[z] << ": " << fixed << setprecision(2) << zonePercent << " %" << endl;
    }
    cout << "\n Заполненные ячейки:" << endl;
    bool hasProducts = false;

    // Проходим по всем зонам, стеллажам, секциям и полкам
    for (int z = 0; z < config.zoneCount; z++) {
        bool zoneHasProducts = false;

        for (int r = 0; r < config.racksPerZone; r++) {
            for (int sec = 0; sec < config.sectionsPerRack; sec++) {
                for (int sh = 0; sh < config.shelvesPerSection; sh++) {
                    const Cell& cell = cells[z][r][sec][sh];
                    if (!cell.productName.empty()) {  // если ячейка не пуста
                        if (!zoneHasProducts) {
                            if (hasProducts) cout << endl;
                            cout << " Зона " << zoneNames[z] << ":" << endl;
                            zoneHasProducts = true;
                            hasProducts = true;
                        }
                        cout << "  " << addressToString(cell.address) << ": "
                             << cell.productName << " (" << cell.quantity << ")" << endl;
                    }
                }
            }
        }
    }
    if (!hasProducts) {
        cout << "  (нет заполненных ячеек)" << endl;
    }
    cout << "\n Пустые ячейки:" << endl;
    bool hasEmpty = false;

    for (int z = 0; z < config.zoneCount; z++) {
        vector<string> emptyAddresses;


        for (int r = 0; r < config.racksPerZone; r++) { // Собираем адреса всех пустых ячеек в зоне
            for (int sec = 0; sec < config.sectionsPerRack; sec++) {
                for (int sh = 0; sh < config.shelvesPerSection; sh++) {
                    const Cell& cell = cells[z][r][sec][sh];
                    if (cell.productName.empty()) {   // если ячейка пуста
                        emptyAddresses.push_back(addressToString(cell.address));
                    }
                }
            }
        }
        if (!emptyAddresses.empty()) { // Выводим пустые ячейки
            if (hasEmpty) cout << endl;
            cout << " Зона " << zoneNames[z] << ":" << endl;
            cout << "  ";

            int count = 0;
            for (const string& addr : emptyAddresses) {
                cout << addr;
                count++;
                if (count < emptyAddresses.size()) {
                    cout << ", ";
                }
                // Каждые 15 адресов переносим на новую строку
                if (count % 15 == 0 && count < emptyAddresses.size()) {
                    cout << endl << "  ";
                }
            }
            cout << endl;
            hasEmpty = true;
        }
    }
    if (!hasEmpty) {
        cout << "  (нет пустых ячеек)" << endl;
    }
    cout << endl;
}

// команда ADD
void handleAdd(const vector<string>& parts) {
    // Проверка формата: ADD <товар> <количество> <адрес>
    if (parts.size() != 4) {
        cout << "Формат: ADD <товар> <количество> <адрес>" << endl;
        return;
    }

    string productName = parts[1];
    int quantity = stoi(parts[2]);
    string addrStr = parts[3];

    if (addrStr.length() != 5) {
        cout << "Ошибка: адрес должен быть из 5 символов (например, А2052)" << endl;
        return;
    }
    Address addr = addressFromString(addrStr);
    if (!isValidAddress(addr)) {
        cout << "Ошибка: неверный адрес" << endl;
        return;
    }
    addProduct(productName, quantity, addr);
}

// команда REMOVE
void handleRemove(const vector<string>& parts) {
    // Проверка формата: REMOVE <товар> <количество> <адрес>
    if (parts.size() != 4) {
        cout << "Формат: REMOVE <товар> <количество> <адрес>" << endl;
        return;
    }
    string productName = parts[1];
    int quantity = stoi(parts[2]);
    string addrStr = parts[3];

    if (addrStr.length() != 5) {
        cout << "Ошибка: адрес должен быть из 5 символов (например, А2052)" << endl;
        return;
    }
    Address addr = addressFromString(addrStr);
    if (!isValidAddress(addr)) {
        cout << "Ошибка: неверный адрес" << endl;
        return;
    }
    removeProduct(productName, quantity, addr);
}

// help
void showHelp() {
    cout << "\nДоступные команды:" << endl;
    cout << "  add <товар> <количество> <адрес>    - добавить товар" << endl;
    cout << "  remove <товар> <количество> <адрес> - удалить товар" << endl;
    cout << "  info                                - показать состояние склада" << endl;
    cout << "  help                                - показать справку" << endl;
    cout << "  exit                                - выход" << endl;
    cout << "\nПример: ADD Апельсины 8 А2052" << endl;
    cout << "Формат адреса: А2052 (зона, стеллаж 01-20, секция 1-5, полка 1-2)" << endl;
}

void processCommand(const string& command) { // Главный обработчик команд
    if (command.empty()) return;

    vector<string> parts; // Разбиваем строку на части
    string part;

    for (char c : command) {
        if (c == ' ') {
            if (!part.empty()) {
                parts.push_back(part);
                part.clear();
            }
        } else {
            part += c;
        }
    }
    if (!part.empty()) {
        parts.push_back(part);
    }
    if (parts.empty()) return;

    if (parts[0] == "add") {  // Определяем команду по первому слову
        handleAdd(parts);
    } else if (parts[0] == "remove") {
        handleRemove(parts);
    } else if (parts[0] == "info") {
        showInfo();
    } else if (parts[0] == "help") {
        showHelp();
    } else if (parts[0] == "exit") {
        cout << "До свидания! ><)" << endl;
        exit(0);
    } else {
        cout << "Неизвестная команда. Введите help" << endl;
    }
}

int main() {
    cout << "Введите help для списка команд\n" << endl;

    initWarehouse();// склад с пустыми ячейками

    string input;
    while (true) {
        getline(cin, input);       // читаем команду
        processCommand(input);     // обрабатываем
    }
    return 0;
}
