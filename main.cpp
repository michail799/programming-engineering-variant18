#include <iostream>

// Функция расчёта времени ожидания для Василия
// Вход: K – номер Василия в очереди (1 ≤ K < 250)
// Выход: hours, minutes – ссылки на часы и минуты ожидания
// Возвращает: 0 – успех, -1 – обслуживание невозможно (NO)
int calculateWaitingTime(int K, int &hours, int &minutes) {
    int free1 = 0;      // время освобождения кассы 1 (минут от 8:00)
    int free2 = 5;      // касса 2 открывается в 8:05
    int start = 0;      // время начала обслуживания текущего клиента

    for (int i = 1; i <= K; ++i) {
        // Выбираем кассу, которая освободится раньше
        if (free1 <= free2) {
            start = free1;
            free1 += 10;
        } else {
            start = free2;
            free2 += 10;
        }

        // Если дошли до Василия
        if (i == K) {
            if (start > 720) {        // 720 минут = 20:00
                return -1;            // не успевает
            } else {
                hours = start / 60;
                minutes = start % 60;
                return 0;             // успевает
            }
        }
    }
    return -1; // заглушка (не должна сработать)
}

// Функция вывода результата
void printResult(int result, int hours, int minutes) {
    if (result == -1) {
        std::cout << "NO" << std::endl;
    } else {
        std::cout << hours << " " << minutes << std::endl;
    }
}

// Главная функция
int main() {
    int K;
    std::cin >> K;
    int hours = 0, minutes = 0;
    int res = calculateWaitingTime(K, hours, minutes);
    printResult(res, hours, minutes);
    return 0;
}
