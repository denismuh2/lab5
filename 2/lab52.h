#pragma once

#include <iostream>
#include <vector>
#include <string>

using namespace std;

// Структура для хранения информации о посетителе
struct Visitor {
    string ticketNumber;  // Номер талона
    int duration;         // Время обслуживания в минутах
};

// Структура для хранения информации о окне
struct Window {
    int totalTime = 0;           // Время обслуживания всех посетителей в окне
    vector<string> tickets;      // Список номеров талонов в окне
};

// Функция для генерации номера талона
string generateTicketNumber(int counter);

// Функция для обработки команды enqueue
void processEnqueue(const string& command, vector<Visitor>& queue, int& ticketCounter);

// Функция для распределения посетителей по окнам
void distributeVisitors(const vector<Visitor>& queue, vector<Window>& windows);

// Функция для поиска наименее загруженного окна
int findBestWindow(const vector<Window>& windows);

// Функция для вывода результатов распределения
void printResults(const vector<Window>& windows);
