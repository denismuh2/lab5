#include "lab54.h"
#include <iostream>
#include <sstream>

using namespace std;

// Определение глоб контейнеров
map<string, int> userToId;
vector<User> users;

// Получение id пользователя (нумерация с 1)
int getUserId(const string& name) {
    // Поиск существующего пользователя
    auto it = userToId.find(name);
    if (it != userToId.end()) {
        return it->second;  // Возвращаем существующий ID
    }
    
    // Создание нового пользователя
    int newId = users.size() + 1;
    User newUser;
    newUser.name = name;
    users.push_back(newUser);      // Добавляем в вектор
    userToId[name] = newId;         // Сохраняем в map имя -> id
    return newId;
}

// Добавление дружбы между пользователями
void addFriend(int id1, int id2) {
    // Нельзя добавить дружбу с самим собой
    if (id1 == id2) return;
    
    // Проверка, уже ли друзья
    bool alreadyFriends = false;
    for (int friendId : users[id1 - 1].friends) {
        if (friendId == id2) {
            alreadyFriends = true;
            break;
        }
    }
    
    // Если не друзья - добавляем обоим
    if (!alreadyFriends) {
        users[id1 - 1].friends.push_back(id2);  // Добавляем id2 в друзья id1
        users[id2 - 1].friends.push_back(id1);
        cout << users[id1 - 1].name << " и " << users[id2 - 1].name
             << " теперь друзья" << endl;
    } else {
        cout << users[id1 - 1].name << " и " << users[id2 - 1].name 
             << " уже друзья" << endl;
    }
}

// Подсчет количества друзей
int countFriends(int id) {
    return users[id - 1].friends.size();
}

// Проверка дружбы между пользователями
bool areFriends(int id1, int id2) {
    // Человек друг самому себе
    if (id1 == id2) return true;
    
    // Поиск id2 в списке друзей id1
    for (int friendId : users[id1 - 1].friends) {
        if (friendId == id2) {
            return true;
        }
    }
    return false;
}

// Обработка запросов
void processRequest(const string& command, const string& arg1, const string& arg2) {
    if (command == "FRIENDS") {
        // Получаем id пользователей и добавляем дружбу
        int id1 = getUserId(arg1);
        int id2 = getUserId(arg2);
        addFriend(id1, id2);
    }
    else if (command == "COUNT") {
        // Получаем id пользователя и выводим количество друзей
        int id = getUserId(arg1);
        cout << countFriends(id) << endl;
    }
    else if (command == "QUESTION") {
        // Получаем id пользователей и проверяем дружбу
        int id1 = getUserId(arg1);
        int id2 = getUserId(arg2);
        cout << (areFriends(id1, id2) ? "Yes" : "No") << endl;
    }
}

int main() {
    cout << "=== СИСТЕМА УЧЕТА ДРУЖЕСКИХ СВЯЗЕЙ ===" << endl;
    cout << "Команды: FRIENDS, COUNT, QUESTION" << endl;
    cout << "Пример: FRIENDS Anna Boris" << endl;
    cout << "        COUNT Anna" << endl;
    cout << "        QUESTION Anna Boris" << endl;
    cout << "Для выхода введите 'EXIT'" << endl;
    cout << "=====================================\n" << endl;
    
    string line;
    cout << "Введите количество запросов (N):" << endl;
    cout << ">>> ";
    int n;
    cin >> n;
    cin.ignore();  // Игнорируем символ новой строки
    
    cout << "\nВводите запросы:" << endl;
    
    // Основной цикл обработки запросов (range-based for loop)
    for (int i = 0; i < n; i++) {
        cout << ">>> ";
        getline(cin, line);  // Считываем всю строку
        
        if (line == "EXIT") break;
        
        // Разбираем строку на команду и аргументы
        stringstream ss(line);
        string command, arg1, arg2;
        ss >> command >> arg1 >> arg2;
        
        // Вызываем соответствующую функцию обработки
        if (command == "FRIENDS") {
            processRequest(command, arg1, arg2);
        }
        else if (command == "COUNT") {
            processRequest(command, arg1, "");
        }
        else if (command == "QUESTION") {
            processRequest(command, arg1, arg2);
        }
    }
    
    // Вывод финальной нумерации всех пользователей
    if (!users.empty()) {
        cout << "\n=== ТЕКУЩАЯ НУМЕРАЦИЯ ПОЛЬЗОВАТЕЛЕЙ ===" << endl;
        cout << "Всего пользователей: " << users.size() << endl;
        for (const auto& user : users) {
            cout << "ID " << userToId[user.name] << ": " << user.name;
            cout << " (друзей: " << user.friends.size() << ")" << endl;
        }
    }
    
    return 0;
}
