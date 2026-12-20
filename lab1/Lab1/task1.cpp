#include <iostream>
#include <limits>
#include <clocale>
using namespace std;

int main()
{
    setlocale(LC_ALL, "Russian");
    const int n = 10;
    double* arr = new double[n];

    cout << "Введите 10 чисел типа double:" << endl;
    for (int i = 0; i < n; ++i)
    {
        if (!(cin >> arr[i]))
        {
            cout << "Ошибка ввода числа." << endl;
            delete[] arr;
            return 1;
        }
    }

    cout << "\nСодержимое массива:" << endl;
    for (int i = 0; i < n; ++i)
        cout << "arr[" << i << "] = " << arr[i] << endl;

    cout << "\nАдрес начала массива: "
        << static_cast<void*>(arr) << endl;
    cout << "\nАдреса элементов и расстояние от начала:" << endl;

    for (int i = 0; i < n; ++i)
    {
        cout << "Элемент arr[" << i << "], адрес: "
            << static_cast<void*>(&arr[i])
            << ", расстояние: "
            << reinterpret_cast<char*>(&arr[i])
            - reinterpret_cast<char*>(arr)
            << " байт" << endl;
    }

    delete[] arr; // Освобождение динамической памяти
    return 0;
}
