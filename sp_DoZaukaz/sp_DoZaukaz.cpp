// sp_DoZaukaz.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <string>

struct Node {
    Node* next = nullptr;
    void (*handler)(std::string);
};

struct EventSystem {
    Node* beg = nullptr;
    int count = 0;
};

void onUserLogin(std::string message) {
    std::cout << "The user is logged in";
}

void onUserLogout(std::string message) {
    std::cout << "The user logged out";
}

void onError(std::string message) {
    std::cout << "An error has occurred!";
}

void handler(std::string message) {
    std::cout << message << std::endl;
}

void registerHandler(EventSystem& system, void(*handler)(std::string), std::string mes) {
    if (system.count < 100) {
        Node nod = 
        system.handlers[system.count] = *handler;
        system.arguments[system.count] = mes;
        system.count++;
    }
    else {
        system.handlers[0] = handler;
        system.arguments[system.count] = mes;
        system.count = 1;
    }
}

void triggerEvent(const EventSystem& system) {
    for (int i = 0; i < system.count; i++) 
    {
        system.handlers[i](system.arguments[i]);
        std::cout << "\n";
    }
}


int main()
{
    EventSystem system;

    for (int i = 0; i < 100000; i++) 
    {
        std::string message = std::to_string(i);
        registerHandler(system, handler, message);
    }

    triggerEvent(system);

    return 0;
}

// Запуск программы: CTRL+F5 или меню "Отладка" > "Запуск без отладки"
// Отладка программы: F5 или меню "Отладка" > "Запустить отладку"

// Советы по началу работы 
//   1. В окне обозревателя решений можно добавлять файлы и управлять ими.
//   2. В окне Team Explorer можно подключиться к системе управления версиями.
//   3. В окне "Выходные данные" можно просматривать выходные данные сборки и другие сообщения.
//   4. В окне "Список ошибок" можно просматривать ошибки.
//   5. Последовательно выберите пункты меню "Проект" > "Добавить новый элемент", чтобы создать файлы кода, или "Проект" > "Добавить существующий элемент", чтобы добавить в проект существующие файлы кода.
//   6. Чтобы снова открыть этот проект позже, выберите пункты меню "Файл" > "Открыть" > "Проект" и выберите SLN-файл.
