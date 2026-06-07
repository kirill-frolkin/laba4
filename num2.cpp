#include <iostream>
#include <vector>
#include <random>
#include <algorithm>
#include <string>
#include <set>

using namespace std;

// Функция для проверки, является ли число простым
bool is_prime(int n)
{
    if (n < 2)
        return false;
    for (int i = 2; i * i <= n; i++)
    {
        if (n % i == 0)
            return false;
    }
    return true;
}

// Функция для проверки наличия хотя бы двух одинаковых цифр в числе
bool has_duplicate_digits(int n)
{
    string s = to_string(n);
    set<char> digits;
    for (char c : s)
    {
        if (!digits.insert(c).second)
            return true; // Если не удалось вставить, значит дубликат
    }
    return false;
}

void print_array(const string &name, const vector<int> &arr)
{
    cout << name << ": ";
    for (int x : arr)
        cout << x << " ";
    cout << endl;
}

int main()
{
    // Настройка генератора mt19937_64
    random_device rd;
    mt19937_64 rng(rd());

    // 1. Создание массивов arr1 и arr2 (n >= 10)
    int n = 12;
    uniform_int_distribution<int> dist10_100(10, 100);
    vector<int> arr1(n), arr2(n);

    for (int i = 0; i < n; ++i)
    {
        arr1[i] = dist10_100(rng);
        arr2[i] = dist10_100(rng);
    }
    cout << "--- Задание 1: Исходные массивы ---" << endl;
    print_array("arr1", arr1);
    print_array("arr2", arr2);

    // 2. Вывод простых чисел из диапазона [10, 70]
    cout << "\n--- Задание 2: Простые числа [10, 70] ---" << endl;
    auto find_primes = [](const vector<int> &arr, const string &name)
    {
        cout << name << " простые: ";
        for (int x : arr)
        {
            if (x >= 10 && x <= 70 && is_prime(x))
                cout << x << " ";
        }
        cout << endl;
    };
    find_primes(arr1, "arr1");
    find_primes(arr2, "arr2");

    // 3. Сортировка: arr1 (убывание), arr2 (возрастание)
    sort(arr1.begin(), arr1.end(), greater<int>());
    sort(arr2.begin(), arr2.end());
    cout << "\n--- Задание 3: После сортировки ---" << endl;
    print_array("arr1 (убывание)", arr1);
    print_array("arr2 (возрастание)", arr2);

    // 4. Обмен: нечетные индексы arr1 <-> четные индексы arr2
    // Индексы: arr1[1] с arr2[0], arr1[3] с arr2[2] и т.д.
    for (int i = 0; i < n - 1; i += 2)
    {
        swap(arr1[i + 1], arr2[i]);
    }
    cout << "\n--- Задание 4: После обмена элементов ---" << endl;
    print_array("arr1", arr1);
    print_array("arr2", arr2);

    // 5. Новый массив (n >= 15), числа [10000, 20000], поиск дубликатов цифр
    int n5 = 15;
    uniform_int_distribution<int> dist10k_20k(10000, 20000);
    vector<int> arr5(n5), result5;

    for (int i = 0; i < n5; ++i)
    {
        arr5[i] = dist10k_20k(rng);
        if (has_duplicate_digits(arr5[i]))
        {
            result5.push_back(arr5[i]);
        }
    }
    cout << "\n--- Задание 5: Массив 10000-20000 ---" << endl;
    print_array("Весь массив", arr5);
    print_array("Числа с совпадающими цифрами", result5);

    return 0;
}