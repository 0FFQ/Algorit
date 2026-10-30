#include <iostream>
#include <cstdlib>
#include <cstring>
#include <windows.h>

using namespace std;

// Предварительное объявление
struct city_t;

// Структура дороги
struct road_t {
    int length;
    city_t* to;
};

// Элемент списка дорог
struct list_road_t {
    road_t* road;
    list_road_t* next;
};

// Структура города
struct city_t {
    char* name;
    list_road_t* roads;
};

// Элемент общего списка городов
struct list_city_t {
    city_t* city;
    list_city_t* next;
};

// Поиск города по названию
city_t* findCity(list_city_t* head, const char* name) {
    list_city_t* current = head->next;

    while (current != nullptr) {
        if (strcmp(current->city->name, name) == 0) {
            return current->city;
        }

        current = current->next;
    }

    return nullptr;
}

// Создание нового города
city_t* newCity(const char* name) {
    city_t* city = (city_t*)malloc(sizeof(city_t));

    if (city == nullptr) {
        perror("malloc");
        return nullptr;
    }

    city->name = (char*)malloc(strlen(name) + 1);

    if (city->name == nullptr) {
        free(city);
        return nullptr;
    }

    strcpy(city->name, name);

    // Фиктивный головной элемент списка дорог
    city->roads = (list_road_t*)malloc(sizeof(list_road_t));

    if (city->roads == nullptr) {
        free(city->name);
        free(city);
        return nullptr;
    }

    city->roads->road = nullptr;
    city->roads->next = nullptr;

    return city;
}

// Добавление города в общий список
bool addCity(list_city_t* head, const char* name) {
    if (strlen(name) == 0 || findCity(head, name) != nullptr) {
        cout << "Город уже существует или название пустое.\n";
        return false;
    }

    city_t* city = newCity(name);

    if (city == nullptr) {
        return false;
    }

    list_city_t* node = (list_city_t*)malloc(sizeof(list_city_t));

    if (node == nullptr) {
        free(city->roads);
        free(city->name);
        free(city);
        return false;
    }

    node->city = city;
    node->next = head->next;
    head->next = node;

    cout << "Город добавлен: " << name << endl;

    return true;
}

// Создание дороги в обоих направлениях
road_t* newRoad(int length, city_t* begin, city_t* end) {
    if (begin == nullptr || end == nullptr ||
        begin == end || length <= 0) {
        return nullptr;
    }

    road_t* road1 = (road_t*)malloc(sizeof(road_t));
    road_t* road2 = (road_t*)malloc(sizeof(road_t));

    list_road_t* node1 =
        (list_road_t*)malloc(sizeof(list_road_t));

    list_road_t* node2 =
        (list_road_t*)malloc(sizeof(list_road_t));

    if (road1 == nullptr || road2 == nullptr ||
        node1 == nullptr || node2 == nullptr) {

        free(road1);
        free(road2);
        free(node1);
        free(node2);

        return nullptr;
    }

    // Дорога из begin в end
    road1->length = length;
    road1->to = end;

    // Обратная дорога из end в begin
    road2->length = length;
    road2->to = begin;

    node1->road = road1;
    node1->next = begin->roads->next;
    begin->roads->next = node1;

    node2->road = road2;
    node2->next = end->roads->next;
    end->roads->next = node2;

    return road1;
}

// Проверка существования дороги
bool roadExists(city_t* begin, city_t* end) {
    list_road_t* current = begin->roads->next;

    while (current != nullptr) {
        if (current->road->to == end) {
            return true;
        }

        current = current->next;
    }

    return false;
}

// Добавление дороги между городами
bool addRoad(int length, city_t* begin, city_t* end) {
    if (begin == nullptr || end == nullptr) {
        cout << "Один из городов не найден.\n";
        return false;
    }

    if (length <= 0 || begin == end) {
        cout << "Некорректная длина дороги или города.\n";
        return false;
    }

    if (roadExists(begin, end)) {
        cout << "Дорога между этими городами уже существует.\n";
        return false;
    }

    if (newRoad(length, begin, end) == nullptr) {
        cout << "Ошибка создания дороги.\n";
        return false;
    }

    cout << "Дорога добавлена: "
         << begin->name << " <-> " << end->name
         << ", длина: " << length << endl;

    return true;
}

// Вывод дорог выбранного города
void printRoads(city_t* city) {
    if (city == nullptr) {
        cout << "Город не найден.\n";
        return;
    }

    cout << "\nДороги города " << city->name << ":\n";

    list_road_t* current = city->roads->next;

    if (current == nullptr) {
        cout << "Дорог нет.\n";
        return;
    }

    while (current != nullptr) {
        cout << " -> " << current->road->to->name
             << " (длина: " << current->road->length << ")\n";

        current = current->next;
    }
}

// Вывод всех городов
void printCities(list_city_t* head) {
    cout << "\nСписок городов:\n";

    list_city_t* current = head->next;

    if (current == nullptr) {
        cout << "Городов нет.\n";
        return;
    }

    while (current != nullptr) {
        cout << current->city->name << endl;
        current = current->next;
    }
}

// Освобождение динамической памяти
void freeGraph(list_city_t* head) {
    list_city_t* cityNode = head->next;

    while (cityNode != nullptr) {
        city_t* city = cityNode->city;

        list_road_t* roadNode = city->roads->next;

        while (roadNode != nullptr) {
            list_road_t* nextRoad = roadNode->next;

            free(roadNode->road);
            free(roadNode);

            roadNode = nextRoad;
        }

        free(city->roads);
        free(city->name);
        free(city);

        list_city_t* nextCity = cityNode->next;

        free(cityNode);
        cityNode = nextCity;
    }

    free(head);
}

// Главная функция
int main() {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    // Фиктивный головной элемент списка городов
    list_city_t* head = (list_city_t*)malloc(sizeof(list_city_t));

    if (head == nullptr) {
        return 1;
    }

    head->city = nullptr;
    head->next = nullptr;

    int choice;

    do {
        cout << "\n===== КАРТА ДОРОГ =====\n";
        cout << "1. Добавить город\n";
        cout << "2. Добавить дорогу\n";
        cout << "3. Вывести дороги города\n";
        cout << "4. Показать все города\n";
        cout << "0. Выход\n";
        cout << "Выберите действие: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Введите число.\n";
            continue;
        }

        cin.ignore(10000, '\n');

        char name1[100];
        char name2[100];
        int length;

        switch (choice) {
            case 1:
                cout << "Название города: ";
                cin.getline(name1, 100);

                addCity(head, name1);
                break;

            case 2: {
                cout << "Первый город: ";
                cin.getline(name1, 100);

                cout << "Второй город: ";
                cin.getline(name2, 100);

                cout << "Длина дороги: ";

                if (!(cin >> length)) {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout << "Введите корректную длину.\n";
                    break;
                }

                cin.ignore(10000, '\n');

                city_t* begin = findCity(head, name1);
                city_t* end = findCity(head, name2);

                addRoad(length, begin, end);
                break;
            }

            case 3:
                cout << "Название города: ";
                cin.getline(name1, 100);

                printRoads(findCity(head, name1));
                break;

            case 4:
                printCities(head);
                break;

            case 0:
                cout << "Завершение программы.\n";
                break;

            default:
                cout << "Нет такого пункта меню.\n";
        }

    } while (choice != 0);

    freeGraph(head);

    return 0;
}
