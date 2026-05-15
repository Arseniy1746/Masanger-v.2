#include <iostream>
#include <memory>
#include <vector>
#include <list>
#include <map>
#include <set>
#include <algorithm>
#include <string>
#include <locale.h>
#include "User.h"
#include "Message.h"

using namespace std;

// Глобальные переменные с использованием STL
vector<unique_ptr<User>> Users;  // динамический массив пользователей
vector<Message> PublicChat;       // публичный чат (вектор сообщений)
vector<vector<Message>> PrivateMessages; // приватные чаты (вектор векторов)
int CurrentUserID = -1;

const int MAX_USERS = 10;
const int MAX_MESSAGES = 30;

// Функция поиска пользователя по ID
User* FindUserByID(int id) {
    if (id >= 0 && id < Users.size() && Users[id]) {
        return Users[id].get();
    }
    return nullptr;
}

// Функция проверки существования имени
bool IsNameExists(const string& name) 
{
    for (const auto& user : Users) 
    {
        if (user && user->GetName() == name) 
        {
            return true;
        }
    }
    return false;
}

// Меню для неавторизованных пользователей
void Register_Menu() 
{
    cout << endl << "        ========================== " << endl;
    cout << "        |        Ч А Т           |" << endl;
    cout << "        |                        |" << endl;
    cout << "        | 1. Регистрация         |" << endl;
    cout << "        | 2. Вход                |" << endl;
    cout << "        | 3. Выход из программы  |" << endl;
    cout << "        ==========================" << endl;
    cout << "Выберите действие: ";
}

// Меню для авторизованных пользователей
void User_Menu() 
{
    cout << endl << "        ==========================" << endl;
    cout << "        |   Добро пожаловать!    |" << endl;
    cout << "        | 1. Написать всем       |" << endl;
    cout << "        | 2. Личное сообщение    |" << endl;
    cout << "        | 3. Показать общий чат  |" << endl;
    cout << "        | 4. Показать мои ЛС     |" << endl;
    cout << "        | 5. Выйти из аккаунта   |" << endl;
    cout << "        | 6. Список пользователей|" << endl;
    cout << "        ==========================" << endl;
    cout << "Выберите действие: ";
}

int main() 
{
    setlocale(LC_ALL, "Russian");

    // Инициализация векторов
    PrivateMessages.resize(MAX_USERS);

    bool Exit = false;

    cout << "Простой консольный чат" << endl;
    cout << "Вводите числа для выбора пунктов меню и ID" << endl;
    cout << "Сообщения, имена и пароли — одно слово без пробелов" << endl << endl;

    while (!Exit) 
    {
        try 
        {
            // Проверяем, авторизован ли пользователь
            if (CurrentUserID == -1) 
            {
                Register_Menu();

                int choice = 0;
                cin >> choice;

                switch (choice) 
                {
                case 1: // Регистрация
                    if (Users.size() >= MAX_USERS) 
                    {
                        cout << "Лимит пользователей достигнут (макс. 10)" << endl;
                        break;
                    }

                    {
                        string name, pass;
                        cout << "Имя (без пробелов): ";
                        cin >> name;

                        // Проверка на уникальность имени
                        if (IsNameExists(name)) {
                            cout << "Пользователь с таким именем уже существует!" << endl;
                            break;
                        }

                        cout << "Пароль (без пробелов): ";
                        cin >> pass;

                        int new_id = Users.size();
                        Users.push_back(make_unique<User>(name, pass, new_id));

                        // Расширяем вектор приватных сообщений при необходимости
                        if (PrivateMessages.size() <= new_id) 
                        {
                            PrivateMessages.resize(new_id + 1);
                        }

                        cout << "Создан пользователь: " << name << endl;
                        cout << "Ваш ID: " << new_id << " — запомните!" << endl;
                    }
                    break;

                case 2: // Вход
                {
                    int id = 0;
                    string pass;
                    cout << "ID: ";
                    cin >> id;
                    cout << "Пароль: ";
                    cin >> pass;

                    if (id < 0 || id >= Users.size() || !Users[id]) 
                    {
                        cout << "Нет такого ID" << endl;
                        break;
                    }

                    if (Users[id]->GetPassword() != pass) 
                    {
                        cout << "Неверный пароль" << endl;
                        break;
                    }

                    CurrentUserID = id;
                    cout << "Добро пожаловать, " << Users[id]->GetName() << "!" << endl;
                }
                break;

                case 3:
                    Exit = true;
                    cout << "До свидания!" << endl;
                    break;

                default:
                    cout << "Нет такого пункта меню" << endl;
                }
            }
            else { // ПОЛЬЗОВАТЕЛЬ АВТОРИЗОВАН
                User_Menu();

                int choice = 0;
                cin >> choice;

                switch (choice) 
                {
                case 1: // Написать всем
                {
                    string text;
                    cout << "Сообщение (одно слово): ";
                    cin >> text;

                    if (PublicChat.size() >= MAX_MESSAGES) 
                    {
                        cout << "Общий чат переполнен!" << endl;
                        break;
                    }

                    PublicChat.push_back(Message(Users[CurrentUserID]->GetName(), text, -1));
                    cout << "Отправлено в общий чат" << endl;
                }
                break;

                case 2: // Личное сообщение
                {
                    int to_id = 0;
                    string text;
                    cout << "ID получателя: ";
                    cin >> to_id;
                    cout << "Сообщение (одно слово): ";
                    cin >> text;

                    if (to_id < 0 || to_id >= Users.size() || !Users[to_id]) 
                    {
                        cout << "Нет такого пользователя" << endl;
                        break;
                    }

                    // Отправляем сообщение в чат отправителя (исходящие)
                    PrivateMessages[CurrentUserID].push_back(
                        Message(Users[CurrentUserID]->GetName(), text, to_id)
                    );

                    // Отправляем сообщение в чат получателя (входящие)
                    PrivateMessages[to_id].push_back(
                        Message(Users[CurrentUserID]->GetName(), text, to_id)
                    );

                    cout << "Отправлено в личку" << endl;
                }
                break;

                case 3: // Показать общий чат
                    cout << endl << "=== Общий чат ===" << endl;
                    if (PublicChat.empty()) 
                    {
                        cout << "Сообщений пока нет" << endl;
                    }
                    else 
                    {
                        for (const auto& msg : PublicChat) 
                        {
                            msg.Print();
                        }
                    }
                    cout << "=================" << endl;
                    break;

                case 4: // Показать мои личные сообщения
                    cout << endl << "=== Мои личные сообщения ===" << endl;
                    if (PrivateMessages[CurrentUserID].empty()) 
                    {
                        cout << "Личных сообщений пока нет" << endl;
                    }
                    else 
                    {
                        for (const auto& msg : PrivateMessages[CurrentUserID]) 
                        {
                            msg.Print();
                        }
                    }
                    cout << "===========================" << endl;
                    break;

                case 5: // Выйти из аккаунта
                    cout << "Выход выполнен. До свидания, "
                        << Users[CurrentUserID]->GetName() << "!" << endl;
                    CurrentUserID = -1;
                    break;

                case 6: // Список пользователей
                    cout << endl << "=== Зарегистрированные пользователи ===" << endl;
                    if (Users.empty()) 
                    {
                        cout << "Пока нет ни одного пользователя." << endl;
                    }
                    else 
                    {
                        for (size_t i = 0; i < Users.size(); ++i) 
                        {
                            if (Users[i]) 
                            {
                                cout << "ID: " << i << " | Имя: " << Users[i]->GetName() << endl;
                            }
                        }
                    }
                    cout << "=======================================" << endl;
                    break;

                default:
                    cout << "Нет такого пункта" << endl;
                }
            }
        }
        catch (const exception& e) 
        {
            cout << "Ошибка: " << e.what() << endl;
            cin.clear();
            cin.ignore(10000, '\n');
        }
        catch (...) 
        {
            cout << "Ошибка! Введите число для выбора пункта меню." << endl;
            cin.clear();
            cin.ignore(10000, '\n');
        }
    }

    cout << endl << "Программа завершена." << endl;
    return 0;
}