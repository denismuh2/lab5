#pragma once

#include <iostream>
#include <string>
#include <vector>
#include <iomanip>

using namespace std;

// Структура для адреса ячейки
struct Address {
    char zone;      // зона: А, Б, В
    int rack;       // номер стеллажа (1-20)
    int section;    // номер секции (1-5)
    int shelf;      // номер полки (1-2)
};

// Структура для ячейки склада
struct Cell {
    Address address;     // адрес ячейки на складе
    string productName;  // название товара
    int quantity;        // количество товара (0-10)
};

// Конфигурация склада
struct WarehouseConfig {
    int zoneCount = 3;              // 3 зоны хранения
    int racksPerZone = 20;          // 20 стеллажей в зоне
    int sectionsPerRack = 5;        // 5 секций на стеллаже
    int shelvesPerSection = 2;      // 2 полки в секции
    int maxCapacity = 600;          // Общее количество ячеек (3*20*5*2=600)
};

// глобальные переменные
extern WarehouseConfig config;
extern vector<vector<vector<vector<Cell>>>> cells;

// Функции для работы с адресами
string addressToString(const Address& addr);
Address addressFromString(const string& str);

// Функции для работы с зонами
int getZoneIndex(char zone);
char getZoneChar(int index);

// Функции для работы со складом
bool isValidAddress(const Address& addr);
Cell* getCell(const Address& addr);
void initWarehouse();

// Основные операции
bool addProduct(const string& productName, int quantity, const Address& addr);
bool removeProduct(const string& productName, int quantity, const Address& addr);

// Вспомогательные функции
int getZoneTotalUnits(int zoneIdx);
void showInfo();

// Обработчики команд
void handleAdd(const vector<string>& parts);
void handleRemove(const vector<string>& parts);
void showHelp();
void processCommand(const string& command);