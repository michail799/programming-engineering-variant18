#include <iostream>
#include <cassert>

// Функция расчёта времени ожидания
int calculateWaitingTime(int K, int &hours, int &minutes) {
    int free1 = 0, free2 = 5, start = 0;
    for (int i = 1; i <= K; ++i) {
        if (free1 <= free2) {
            start = free1;
            free1 += 10;
        } else {
            start = free2;
            free2 += 10;
        }
        if (i == K) {
            if (start > 720) return -1;
            hours = start / 60;
            minutes = start % 60;
            return 0;
        }
    }
    return -1;
}

// Функция вывода результата
void printResult(int result, int hours, int minutes) {
    if (result == -1) std::cout << "NO\n";
    else std::cout << hours << " " << minutes << "\n";
}

// Тесты белого ящика
void testWhiteBox() {
    int h, m, res;
    res = calculateWaitingTime(1, h, m);
    assert(res == 0 && h == 0 && m == 0);

    res = calculateWaitingTime(2, h, m);
    assert(res == 0 && h == 0 && m == 10);

    res = calculateWaitingTime(20, h, m);
    assert(res == 0 && h == 1 && m == 35);

    res = calculateWaitingTime(235, h, m);
    assert(res == -1);

    std::cout << "White box tests passed.\n";
}

// Тесты чёрного ящика
void testBlackBox() {
    int h, m, res;
    std::cout << "Black box test results:\n";
    res = calculateWaitingTime(1, h, m);
    std::cout << "K=1 -> "; printResult(res, h, m);
    res = calculateWaitingTime(2, h, m);
    std::cout << "K=2 -> "; printResult(res, h, m);
    res = calculateWaitingTime(20, h, m);
    std::cout << "K=20 -> "; printResult(res, h, m);
    res = calculateWaitingTime(235, h, m);
    std::cout << "K=235 -> "; printResult(res, h, m);
}

// Временный main для запуска тестов (для проверки)
int main() {
    testWhiteBox();
    testBlackBox();
    return 0;
}