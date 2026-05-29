#pragma once
#include <vector>
#include <string>
#include <map>

using namespace std;

// Структура для хранения информации о пользователе
struct User {
    string name;              // Имя пользователя
    vector<int> friends;      // Список ID друзей
};

// Глобальные контейнеры для хранения всех пользователей
extern map<string, int> userToId;    // Отображение имени -> ID
extern vector<User> users;            // Список всех пользователей

// Получить ID пользователя по имени (создает нового, если не существует)
int getUserId(const string& name);

// Добавить дружбу между двумя пользователями
void addFriend(int id1, int id2);

// Подсчитать количество друзей пользователя
int countFriends(int id);

// Проверить, являются ли пользователи друзьями
bool areFriends(int id1, int id2);

