#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include "TPerson.h"

using namespace std;


class TSpisok
{
private:
    vector<TPerson> persons;
    string fileName;
public:
    TSpisok() : TSpisok("temp.dat") {}
    TSpisok(string s)
    {
        ifstream file(s);
        if (file.is_open())
        {
            persons.clear();
            string line;
            while (!file.eof())
            {
                string f, n, o;
                if (file >> f >> n >> o)
                {
                    TPerson person(f, n, o);
                    AddPerson(person);
                }
            }
            file.close();
        }
        else
            throw runtime_error("Не удалось открыть файл");
    }
    void AddPerson(TPerson person)
    {
        persons.push_back(person);

    }
    int CountPers()
    {
        return persons.size();
    }
    string PersonListS(int i)
    {
        return persons[i].FullData();
    }
    TPerson& PersonListP(int i)
    {
        return persons[i];
    }
};


int main()
{
    setlocale(LC_ALL, "Russian");
    cout << "Введите название файла ";
    string fileName;
    cin >> fileName;

    bool isExit = false;
    while (!isExit)
    {
        cout << "Выберите действие\n";
        cout << "1 - добавить нового человека\n";
        cout << "2 - узнать кол-во людей в списке\n";
        cout << "3 - узнать ФИО i-го\n";
        cout << "0 - выход\n";
        int com;
        cin >> com;
        string f, n, o;
        TSpisok spisok(fileName);
        switch (com)
        {
        case 0:
            isExit = true;
            break;
        case 1:
        {
            cout << "Введите фамилию ";
            cin >> f;
            cout << "Введите имя ";
            cin >> n;
            cout << "Введите отчество ";
            cin >> o;
            TPerson person(f, n, o);
            spisok.AddPerson(person);
            ofstream f(fileName, ios::app);
            f.imbue(locale("ru_RU.UTF-8"));
            person.WriteData(f);
            f.close();
            break;
        }
        case 2:
            cout << "Кол-во людей " << spisok.CountPers() << endl;
            break;
        case 3:
            int num;
            cout << "Введите i ";
            cin >> num;
            cout << spisok.PersonListS(--num) << endl;
            break;
        default:
            cout << "Не известная команда\n";
            break;
        }

    }
}
