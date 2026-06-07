#include <iostream>
#include <vector>
#include <cstdint> // Для uint32_t

using namespace std;

// Функция генерации следующего числа по алгоритму Xorshift
uint32_t xorshift32(uint32_t &state)
{
    uint32_t x = state;
    x ^= (x << 13);
    x ^= (x >> 17);
    x ^= (x << 5);
    state = x;
    return x;
}

int main()
{
    // Параметры
    uint32_t seed;
    cout << "Начальное состояние = "; //= 123456789; // Начальное состояние из примера
    cin >> seed;
    int N;
    cout << "N = ";
    cin >> N;
    // Количество генерируемых чисел

    cout << "--- Алгоритм Xorshift ---" << endl;
    cout << "Начальное значение (seed): " << seed << endl;
    cout << "Количество чисел (N): " << N << endl;
    cout << "Результат: " << endl;

    uint32_t current_state = seed;

    // Выводим первое число (само начальное состояние, как в примере)
    cout << current_state << " ";

    // Генерируем и выводим последующие N-1 чисел
    for (int i = 1; i < N; ++i)
    {
        cout << xorshift32(current_state) << " ";
    }

    cout << endl;

    return 0;
}