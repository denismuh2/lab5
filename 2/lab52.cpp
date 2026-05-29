#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>
#include <iomanip>
#include "lab52.h"

using namespace std;

// Функция для генерации номера талона
string generateTicketNumber(int counter) {
    stringstream ticketStream;
    ticketStream << "T" << setw(3) << setfill('0') << counter;
    return ticketStream.str();
}

// Функция для обработки команды enqueue
void processEnqueue(const string& command, vector<Visitor>& queue, int& ticketCounter) {
    stringstream ss(command);
    string cmd;
    int duration;
    ss >> cmd >> duration;

    // Генерируем номер талона
    string ticketNumber = generateTicketNumber(ticketCounter);

    // Добавляем посетителя в очередь
    queue.push_back({ticketNumber, duration});
    cout << ticketNumber << endl;
    ticketCounter++;
}

// Функция для поиска наименее загруженного окна
int findBestWindow(const vector<Window>& windows) {
    int bestWindowIndex = 0;
    int minTotalTime = windows[0].totalTime;

    for (size_t i = 1; i < windows.size(); i++) {
        if (windows[i].totalTime < minTotalTime) {
            minTotalTime = windows[i].totalTime;
            bestWindowIndex = i;
        }
    }
    return bestWindowIndex;
}

// Функция для распределения посетителей по окнам
void distributeVisitors(const vector<Visitor>& queue, vector<Window>& windows) {
    for (const auto& visitor : queue) {
        int bestWindowIndex = findBestWindow(windows);
        windows[bestWindowIndex].tickets.push_back(visitor.ticketNumber);
        windows[bestWindowIndex].totalTime += visitor.duration;
    }
}

// Функция для вывода результатов распределения
void printResults(const vector<Window>& windows) {
    cout << endl;
    for (size_t i = 0; i < windows.size(); i++) {
        cout << "Окно " << (i + 1) << " (" << windows[i].totalTime << " минут): ";

        for (size_t j = 0; j < windows[i].tickets.size(); j++) {
            cout << windows[i].tickets[j];
            if (j < windows[i].tickets.size() - 1) {
                cout << ", ";
            }
        }
        cout << endl;
    }
}

int main() {
    int numWindows;
    cout << "Введите количество окон:\n>>> ";
    cin >> numWindows;
    cin.ignore();

    vector<Visitor> queue;  // Очередь посетителей
    int ticketCounter = 1;   // Счётчик номеров талонов (начинается с 1)

    string command;
    while (true) {
        cout << ">>> ";
        getline(cin, command);

        // Находим команду enqueue (независимо от регистра)
        string cmdLower = command;
        transform(cmdLower.begin(), cmdLower.end(), cmdLower.begin(), ::tolower);

        if (cmdLower.find("enqueue") == 0) {
            processEnqueue(command, queue, ticketCounter);
        }
        else if (cmdLower == "distribute") {
            break;
        }
        else {
            cout << "Неизвестная команда. Используйте 'enqueue <время>' или 'distribute'" << endl;
        }
    }

    // Создаём массив окон заданного размера
    vector<Window> windows(numWindows);

    // Распределение посетителей по окнам
    distributeVisitors(queue, windows);

    // Вывод результатов
    printResults(windows);

    return 0;
}
