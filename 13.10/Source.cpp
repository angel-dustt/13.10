#include <iostream>
#include <iomanip>
#include <ctime>
#include <cstdlib>
using namespace std;

const int WAGONS = 18;
const int SEATS = 36;

void initializeSeats(int seats[WAGONS][SEATS], bool randomFill) {
    srand(time(0));
    for (int i = 0; i < WAGONS; i++) {
        for (int j = 0; j < SEATS; j++) {
            if (randomFill) seats[i][j] = rand() % 2;
            else seats[i][j] = 0;
        }
    }
}

void displaySeats(int seats[WAGONS][SEATS]) {
    cout << "\nСостояние мест в поезде (0 - свободно, 1 - занято):\n\n";
    cout << setw(6) << "Вагон\\Место";
    for (int j = 0; j < SEATS; j++) cout << setw(3) << j + 1;
    cout << "\n";
    for (int i = 0; i < WAGONS; i++) {
        cout << setw(6) << i + 1;
        for (int j = 0; j < SEATS; j++)
            cout << setw(3) << seats[i][j];
        cout << "\n";
    }
}

bool bookSeat(int seats[WAGONS][SEATS], int wagon, int seat) {
    if (wagon < 1 || wagon > WAGONS || seat < 1 || seat > SEATS) return false;
    if (seats[wagon - 1][seat - 1] == 1) return false;
    seats[wagon - 1][seat - 1] = 1;
    return true;
}

bool freeSeat(int seats[WAGONS][SEATS], int wagon, int seat) {
    if (wagon < 1 || wagon > WAGONS || seat < 1 || seat > SEATS) return false;
    if (seats[wagon - 1][seat - 1] == 0) return false;
    seats[wagon - 1][seat - 1] = 0;
    return true;
}

int freeSeatsInWagon(int seats[WAGONS][SEATS], int wagon) {
    if (wagon < 1 || wagon > WAGONS) return -1;
    int count = 0;
    for (int j = 0; j < SEATS; j++)
        if (seats[wagon - 1][j] == 0) count++;
    return count;
}

int totalFreeSeats(int seats[WAGONS][SEATS]) {
    int total = 0;
    for (int i = 0; i < WAGONS; i++)
        for (int j = 0; j < SEATS; j++)
            if (seats[i][j] == 0) total++;
    return total;
}

int main() {
    setlocale(LC_ALL, "Ru");
    int seats[WAGONS][SEATS];
    cout << "Выберите режим заполнения мест:\n1 - Рандомное заполнение\n2 - Всё пусто\nВыбор: ";
    int mode;
    cin >> mode;
    if (mode == 1) initializeSeats(seats, true);
    else initializeSeats(seats, false);

    while (true) {
        cout << "\nМеню:\n";
        cout << "1 - Показать места\n";
        cout << "2 - Забронировать место\n";
        cout << "3 - Освободить место\n";
        cout << "4 - Колво свободных мест в вагоне\n";
        cout << "5 - Общее кол-во свободных мест\n";
        cout << "0 - Выход\n";
        cout << "Выберите действие: ";
        int choice;
        cin >> choice;

        if (choice == 0) break;
        else if (choice == 1) displaySeats(seats);
        else if (choice == 2) {
            int w, s;
            cout << "Введите номер вагона и места: ";
            cin >> w >> s;
            if (bookSeat(seats, w, s)) cout << "Место забронировано\n";
            else cout << "Ошибка! Место занято или неверный ввод\n";
        }
        else if (choice == 3) {
            int w, s;
            cout << "Введите номер вагона и места: ";
            cin >> w >> s;
            if (freeSeat(seats, w, s)) cout << "Место освобождено\n";
            else cout << "Ошибка! Место уже свободно или неверный ввод\n";
        }
        else if (choice == 4) {
            int w;
            cout << "Введите номер вагона: ";
            cin >> w;
            int freeSeats = freeSeatsInWagon(seats, w);
            if (freeSeats >= 0) cout << "Свободных мест в вагоне " << w << ": " << freeSeats << "\n";
            else cout << "Неверный номер вагона\n";
        }
        else if (choice == 5) {
            int total = totalFreeSeats(seats);
            cout << "Общее количество свободных мест: " << total << "\n";
        }
        else cout << "Неверный выбор\n";
    }

    cout << "Программа завершена\n";
    return 0;
}
