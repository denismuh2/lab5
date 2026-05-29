#pragma once

#include <string>
#include <vector>
#include <map>
#include <set>

using namespace std;

enum class Type {
    CREATE_TRAIN,
    TRAINS_FOR_TOWN,
    TOWNS_FOR_TRAIN,
    TRAINS
};

struct Train {
    string name;
    vector<string> towns;
};

// Функции для работы с системой
void createTrain(map<string, Train>& trains,
                 const string& trainName,
                 const vector<string>& towns);

void showTrainsForTown(const map<string, Train>& trains,
                       const string& town);

void showTownsForTrain(const map<string, Train>& trains,
                       const string& trainName);

void showAllTrains(const map<string, Train>& trains);
