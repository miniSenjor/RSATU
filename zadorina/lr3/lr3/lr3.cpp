#include <iostream>
#include <vector>
#include <limits>
#include "IStorage.h"
#include "TDat.h"
#include "TDatLinInt.h"
#include "TDatSplInt.h"
#include "TDatLinIntZ.h"
#include "TDatSplIntZ.h"

using namespace std;

void PrintStats(double xmin, double xmax, double ymin, double ymax, int count) {
    cout << endl;
    cout << "Точек=" << count
        << ", x [" << xmin << ", " << xmax << "]"
        << ", y [" << ymin << ", " << ymax << "]" << endl << endl;
}

void WorkWithFunc(bool isVec) {
    VectorStorage vec;
    ArrayStorage arr;
    TDat* dat;
    TDatLinInt* lin;
    TDatSplInt* spl;
    TDatLinIntZ* linZ;
    TDatSplIntZ* splZ;
    if (isVec) {
        dat = new TDat(vec);
        lin = new TDatLinInt(vec);
        spl = new TDatSplInt(vec);
        linZ = new TDatLinIntZ(vec);
        splZ = new TDatSplIntZ(vec);
    }
    else {
        dat = new TDat(arr);
        lin = new TDatLinInt(arr);
        spl = new TDatSplInt(arr);
        linZ = new TDatLinIntZ(arr);
        splZ = new TDatSplIntZ(arr);
    }
    int choice;
    do {
        if (dat->GetCount())
        PrintStats(dat->GetXmin(), dat->GetXmax(), dat->GetYmin(), dat->GetYmax(), dat->GetCount());
        cout << "Выберите команду:" << endl;
        cout << "1 - добавить точку" << endl;
        cout << "2 - удалить все точки" << endl;
        cout << "3 - вычислить f(x)" << endl;
        cout << "4 - добавить случайную точку" << endl;
        cout << "0 - выход" << endl;
        cout << "Ваш выбор: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore((numeric_limits<streamsize>::max)(), '\n');
            cout << "Неверный выбор" << endl;
            continue;
        }

        switch (choice) {
            case 1: {
                double x, y;
                cout << "Введите x: ";
                cin >> x;
                cout << "Введите f(x): ";
                cin >> y;
                dat->AddPoint(x, y);
                lin->UpdateRange();
                spl->UpdateRange();
                linZ->UpdateRange();
                splZ->UpdateRange();
            }
                break;
            case 2: {
                dat->RemoveAll();
                lin->UpdateRange();
                spl->UpdateRange();
                linZ->UpdateRange();
                splZ->UpdateRange();
                cout << "Все точки удалены" << endl;
            }
                break;
            case 3: {
                double x;
                cout << "Введите x: "; cin >> x;
                cout << "TDat       f(" << x << ") = " << dat->GetValue(x) << endl;
                cout << "TDatLinInt f(" << x << ") = " << lin->GetValue(x) << endl;
                cout << "TDatSplInt f(" << x << ") = " << spl->GetValue(x) << endl;
                cout << "TDatLinIntZ f(" << x << ") = " << linZ->GetValue(x) << endl;
                cout << "TDatSplIntZ f(" << x << ") = " << splZ->GetValue(x) << endl;
            }
                break;
            case 4: {
                double x = rand() % 100 / 10.0;
                double y = rand() % 100 / 10.0;
                dat->AddPoint(x, y);
                cout << "Добавлено x = " << x << " y = " << y << endl;
                lin->UpdateRange(); spl->UpdateRange();
                linZ->UpdateRange(); splZ->UpdateRange();
            }
                break;
            case 0:    
                delete dat;
                delete lin;
                delete spl;
                delete linZ;
                delete splZ;
                return;
            default:
                cout << "Неверный выбор" << endl;
                  break;
        }
    } while (true);
    delete dat;
    delete lin;
    delete spl;
    delete linZ;
    delete splZ;
    return;
}

int main() {
    setlocale(LC_ALL, "ru");

    int choice;
    do {
        cout << "Выберите вид:" << endl;
        cout << "1 - массивы" << endl;
        cout << "2 - векторы" << endl;
        cout << "0 - выход" << endl;
        cout << "Ваш выбор: ";
        
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore((numeric_limits<streamsize>::max)(), '\n');
            cout << "Неверный выбор" << endl;
            continue;
        }

        if (choice == 1) {
            cout << "Массивы" << endl;
            WorkWithFunc(false);
        }
        else if (choice == 2) {
            cout << "Векторы" << endl;
            WorkWithFunc(true);
        }
        else if (choice == 0) {
            cout << "Выход" << endl;
            break;
        }
        else {
            cout << "Неверный выбор" << endl;
        }
    } while (true);

    return 0;
}