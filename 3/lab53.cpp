#include "lab53.h"
#include <iostream>
#include <sstream>
#include <algorithm>

using namespace std;

// Функция создания нового поезда
void createTrain(map<string, Train>& trains,  // Ссылка на map со всеми поездами
                 const string& trainName, // Имя поезда
                 const vector<string>& towns) { // города

    if (trains.find(trainName) != trains.end()) {
        cout << "Ошибка: Поезд с именем " << trainName << " уже создан" << endl;
        return;
    }
    // Проверка: поезд должен иметь минимум 2 города
    if (towns.size() < 2) {
        cout << "Ошибка: Поезд не может быть создан с " << towns.size() << " городами (нужно минимум 2)" << endl;
        return;
    }
    set<string> uniqueTowns;  // уникальные названия городов
    for (const auto& town : towns) {
        if (uniqueTowns.find(town) != uniqueTowns.end()) {
            cout << "Ошибка: Поезд не может быть создан с двумя одинаковыми городами" << endl;
            return;  // Выход из функции при обнаружении дубликата
        }
        uniqueTowns.insert(town);
    }

    // Создаем новый поезд и заполняем его поля
    Train newTrain;
    newTrain.name = trainName;
    newTrain.towns = towns;
    trains[trainName] = newTrain;

    cout << "Поезд " << trainName << " создан" << endl;
}

// Функция всех поездов, проходящих через указанный город
void showTrainsForTown(const map<string, Train>& trains,
                       const string& town) {

    vector<string> trainsThroughTown;  // имена поездов через указанный город

    // Поиск всех поездов, проходящих через указанный город
    for (const auto& trainPair : trains) {
        const Train& train = trainPair.second;      // Получаем ссылку на объект поезда
        for (const auto& trainTown : train.towns) {
            if (trainTown == town) {
                trainsThroughTown.push_back(train.name);
                break;
            }
        }
    }
    // Вывод результата
    if (trainsThroughTown.empty()) {
        cout << "Ошибка: Город " << town << " не найден" << endl;
    } else {
        cout << "Поезда через город " << town << ": ";
        for (size_t i = 0; i < trainsThroughTown.size(); ++i) {
            if (i > 0) cout << ", ";
            cout << trainsThroughTown[i];
        }
        cout << endl;
    }
}

// Функция показа всех городов для указанного поезда
void showTownsForTrain(const map<string, Train>& trains,// Константная ссылка на map с поездами
                       const string& trainName) {

    auto it = trains.find(trainName);
    if (it == trains.end()) {
        cout << "Ошибка: Поезд " << trainName << " не найден" << endl;
        return;
    }
    const Train& train = it->second;  // Получаем ссылку на найденный поезд

    // Вывод всех городов маршрута поезда в одну строку
    cout << "Города поезда " << trainName << ": ";
    for (const auto& town : train.towns) {
        cout << town << " ";
    }
    cout << endl;

    // Для каждого города маршрута показываем, какие еще поезда его проезжают
    for (const auto& town : train.towns) {
        vector<string> otherTrains;

        // Поиск других поездов (кроме текущего), проходящих через этот город
        for (const auto& otherTrainPair : trains) {
            const Train& otherTrain = otherTrainPair.second;
            if (otherTrain.name != trainName) {  // Исключаем текущий поезд
                for (const auto& otherTown : otherTrain.towns) {  // Перебираем города другого поезда
                    if (otherTown == town) {
                        otherTrains.push_back(otherTrain.name);
                        break;
                    }
                }
            }
        }
        cout << "Город " << town << ": "; // Вывод информации о текущем городе
        if (otherTrains.empty()) {
            cout << "-";
        } else {
            for (size_t i = 0; i < otherTrains.size(); ++i) {
                if (i > 0) cout << ", ";
                cout << otherTrains[i];
            }
        }
        cout << endl;
    }
}

// Функция вывода всех поездов с их маршрутами
void showAllTrains(const map<string, Train>& trains) {  // Константная ссылка на map с поездами
    if (trains.empty()) {
        cout << "Ошибка: Поезда не найдены" << endl;
        return;
    }

    // Перебираем все поезда и выводим их маршруты
    for (const auto& trainPair : trains) {
        const Train& train = trainPair.second;
        cout << "Поезд " << train.name << ": ";  // Выводим имя поезда
        for (const auto& town : train.towns) {
            cout << town << " ";
        }
        cout << endl;
    }
}

int main() {
    map<string, Train> trains;  // Хранилище всех поездов (ключ - имя поезда, значение - структура Train)
    string input;

    // Вывод приветствия и списка доступных команд
    cout << "Доступные команды:" << endl;
    cout << "CREATE_TRAIN <имя> <кол-во городов> <город1> <город2> ..." << endl;
    cout << "TRAINS_FOR_TOWN <город>" << endl;
    cout << "TOWNS_FOR_TRAIN <поезд>" << endl;
    cout << "TRAINS" << endl;
    cout << "EXIT - выход" << endl;

    // Главный цикл обработки команд
    while (true) {
        cout << ">>> ";
        getline(cin, input);  // Считываем строку команды

        if (input == "EXIT" || input == "exit") {
            break;
        }
        istringstream iss(input);  // Создаем поток для разбора строки команды
        string command;
        iss >> command;

        // Обработка команды CREATE_TRAIN
        if (command == "CREATE_TRAIN") {
            string trainName;
            int townCount;
            iss >> trainName >> townCount;  // Читаем имя поезда и количество городов

            vector<string> towns;
            for (int i = 0; i < townCount; ++i) {
                string town;
                iss >> town;
                towns.push_back(town);
            }
            createTrain(trains, trainName, towns);
        }
        // Обработка команды TRAINS_FOR_TOWN
        else if (command == "TRAINS_FOR_TOWN") {
            string town;
            iss >> town;
            showTrainsForTown(trains, town);
        }
        // Обработка команды TOWNS_FOR_TRAIN
        else if (command == "TOWNS_FOR_TRAIN") {
            string trainName;
            iss >> trainName;  // Читаем имя поезда
            showTownsForTrain(trains, trainName);
        }
        // Обработка команды TRAINS (показать все поезда)
        else if (command == "TRAINS") {
            showAllTrains(trains);  // Вызываем функцию показа всех поездов
        }
        else {
            cout << "Неизвестная команда" << endl;
        }
    }
    return 0;
}
