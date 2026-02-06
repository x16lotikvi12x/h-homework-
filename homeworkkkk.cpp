#include <iostream>
#include <fstream>
#include <string>
#include <stdexcept>

using namespace std;

const int MAX_ROUTES = 10;
const int MAX_VEHICLES = 10;

class Vehicle {
private:
    int id;
    string type;
    int capacity;
    int currentPassengers;

public:
    Vehicle() : id(0), type(""), capacity(0), currentPassengers(0) {}

    Vehicle(int id, const string& type, int capacity)
        : id(id), type(type), capacity(capacity), currentPassengers(0) {}

    void board(int count) {
        if (count < 0)
            throw invalid_argument("Відʼємна кількість");
        if (currentPassengers + count > capacity)
            throw overflow_error("Переповнення транспорту");
        currentPassengers += count;
    }

    void unboard(int count) {
        if (count < 0)
            throw invalid_argument("Відʼємна кількість");
        if (count > currentPassengers)
            throw overflow_error("Недостатньо пасажирів");
        currentPassengers -= count;
    }

    int getPassengers() const {
        return currentPassengers;
    }

    void print() const {
        cout << "ID: " << id
             << " | Тип: " << type
             << " | Пасажири: "
             << currentPassengers << "/" << capacity << endl;
    }

    void save(ofstream& out) const {
        out << id << " " << type << " "
            << capacity << " " << currentPassengers << endl;
    }

    void load(ifstream& in) {
        in >> id >> type >> capacity >> currentPassengers;
    }
};


class Route {
private:
    int routeNumber;
    Vehicle vehicles[MAX_VEHICLES];
    int vehicleCount;

public:
    Route() : routeNumber(0), vehicleCount(0) {}
    Route(int number) : routeNumber(number), vehicleCount(0) {}

    int getNumber() const {
        return routeNumber;
    }

    void addVehicle(const Vehicle& v) {
        if (vehicleCount >= MAX_VEHICLES)
            throw runtime_error("Забагато транспорту");
        vehicles[vehicleCount++] = v;
    }

    Vehicle& getVehicle(int index) {
        if (index < 0 || index >= vehicleCount)
            throw out_of_range("Неправильний індекс транспорту");
        return vehicles[index];
    }

    int totalPassengers() const {
        int sum = 0;
        for (int i = 0; i < vehicleCount; i++)
            sum += vehicles[i].getPassengers();
        return sum;
    }

    void printRoute() const {
        cout << "\nМаршрут №" << routeNumber << endl;
        for (int i = 0; i < vehicleCount; i++)
            vehicles[i].print();
        cout << "Навантаження маршруту: "
             << totalPassengers() << endl;
    }

    void save(ofstream& out) const {
        out << routeNumber << " " << vehicleCount << endl;
        for (int i = 0; i < vehicleCount; i++)
            vehicles[i].save(out);
    }

    void load(ifstream& in) {
        in >> routeNumber >> vehicleCount;
        for (int i = 0; i < vehicleCount; i++)
            vehicles[i].load(in);
    }
};


class CityTransportSystem {
private:
    Route routes[MAX_ROUTES];
    int routeCount;

public:
    CityTransportSystem() : routeCount(0) {}

    void addRoute(const Route& r) {
        if (routeCount >= MAX_ROUTES)
            throw runtime_error("Забагато маршрутів");
        routes[routeCount++] = r;
    }

    Route& findRoute(int number) {
        for (int i = 0; i < routeCount; i++)
            if (routes[i].getNumber() == number)
                return routes[i];
        throw runtime_error("Маршрут не знайдено");
    }

    int cityLoad() const {
        int sum = 0;
        for (int i = 0; i < routeCount; i++)
            sum += routes[i].totalPassengers();
        return sum;
    }

    void printAllRoutes() const {
        for (int i = 0; i < routeCount; i++)
            routes[i].printRoute();
    }

    void saveToFile() const {
        ofstream out("city.txt");
        out << routeCount << endl;
        for (int i = 0; i < routeCount; i++)
            routes[i].save(out);
    }
    void loadFromFile() {
        ifstream in("city.txt");
        if (!in)
            throw runtime_error("Файл не знайдено");

        in >> routeCount;
        for (int i = 0; i < routeCount; i++)
            routes[i].load(in);
    }
};

int main() {
    CityTransportSystem system;
    int choice;

    do {
        cout << "\n--- МЕНЮ ---\n";
        cout << "1 - Додати маршрут\n";
        cout << "2 - Додати транспорт до маршруту\n";
        cout << "3 - Посадити пасажирів\n";
        cout << "4 - Висадити пасажирів\n";
        cout << "5 - Показати всі маршрути\n";
        cout << "6 - Показати навантаження міста\n";
        cout << "7 - Зберегти у файл\n";
        cout << "8 - Завантажити з файлу\n";
        cout << "0 - Вийти\n";
        cout << "Ваш вибір: ";

        cin >> choice;

        try {
            if (choice == 1) {
                int n;
                cout << "Введіть номер маршруту: ";
                cin >> n;
                system.addRoute(Route(n));
                cout << "Маршрут додано\n";
            }
            else if (choice == 2) {
                int r, id, cap;
                string type;
                cout << "Введіть: маршрут ID тип місткість\n";
                cin >> r >> id >> type >> cap;
                system.findRoute(r).addVehicle(Vehicle(id, type, cap));
                cout << "Транспорт додано\n";
            }
            else if (choice == 3) {
                int r, i, c;
                cout << "Введіть: маршрут індекс_транспорту пасажири\n";
                cin >> r >> i >> c;
                system.findRoute(r).getVehicle(i).board(c);
                cout << "Пасажири посаджені\n";
            }
            else if (choice == 4) {
                int r, i, c;
                cout << "Введіть: маршрут індекс_транспорту пасажири\n";
                cin >> r >> i >> c;
                system.findRoute(r).getVehicle(i).unboard(c);
                cout << "Пасажири висаджені\n";
            }
            else if (choice == 5) {
                system.printAllRoutes();
            }
            else if (choice == 6) {
                cout << "Загальне навантаження міста: "
                     << system.cityLoad() << endl;
            }
            else if (choice == 7) {
                system.saveToFile();
                cout << "Збережено у city.txt\n";
            }
            else if (choice == 8) {
                system.loadFromFile();
                cout << "Дані завантажено\n";
            }
        }
        catch (exception& e) {
            cout << "ПОМИЛКА: " << e.what() << endl;
        }

    } while (choice != 0);

    cout << "Програма завершена\n";
    return 0;
}