#include <iostream>
#include <cstddef>
#include <stdexcept>
#include <algorithm>
#include <initializer_list>
#include <windows.h>
#include "Vector.h"

using namespace std;

int main()
{
    SetConsoleOutputCP(1251);
    Vector v = { 1, 2, 3, 4, 5 };
    cout << "Исходный вектор: " << v << endl;
    cout << "Размер: " << v() << endl;

    v[2] = 30;
    cout << "После изменения: " << v << endl;
    
    Vector::iterator iter = v.end();
    cout << "Задом наперед: ";
    while (iter != v.begin()){
        --iter;
        cout << *iter << " ";
    }
    cout << endl;

    Vector v2;
    cin >> v2;
    cout << "Введённый вектор: " << v2 << endl;

    cout << "Элементы через итератор: ";
    for (Vector::iterator it = v2.begin(); it != v2.end(); ++it) {
        cout << *it << " ";
    }
    cout << endl;

    iter = v2.end();
    cout << "Задом наперед: ";
    while (iter != v2.begin()) {
        --iter;
        cout << *iter << " ";
    }
    cout << endl;

    Vector::iterator it = v2.begin();
    cout << "Первый элемент: " << *it << endl;
    ++it;
    cout << "Второй элемент (после ++): " << *it << endl;
    --it;
    cout << "Снова первый (после --): " << *it << endl;

    return 0;
}
