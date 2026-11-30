#include <iostream>
#include <map>
#include <string>
#include <fstream>
#include <windows.h>

using namespace std;

int main()
{
	SetConsoleOutputCP(1251);
	string fileName;
    map<string, int> dict;
	while (true) {
		cout << "Введите название файла ";
		//cin.ignore();
		//getline(cin, fileName);
        cin >> fileName;
		ifstream file(fileName);
        if (file.is_open())
        {
            string line;
            while (!file.eof())
            {
                file >> line;
                dict[line]++;
            }
            file.close();
            break;
        }
        else
            throw runtime_error("Не удалось открыть файл");
	}
    while (true)
    {
        cout << " 1 - поиск слова в словаре\n"
            << " 2 - сортировка\n"
            << " 3 - вывод словаря\n"
            << " 3 - самое частое слово\n"
            << " 4 - самые редкие слова\n"
            << " 5 - вывод слов на букву\n"
            << " 0 - Выход\n"
            << "Выбор: ";

        int choice;
        if (!(cin >> choice)) {
            cin.clear();
            cout << "Введите число.\n";
            continue;
        }

        try {
            switch (choice) {
                case 1: {
                    cout << "Введите слово ";
                    string s;
                    cin >> s;
                    int count = 0;
                    if (dict.count(s))
                        count = dict[s];
                    cout << s << " встречается " << count << "раз\n";
                }
                break;
                case 2: {
                    int sort1, sort2;
                    cout << "Сортировка 1 - по возрастанию \n2 - по убыванию";
                    cin >> sort1;
                    cout << "Сортировка 1 - по алфавиту \n2 - по частоте";
                    cin >> sort2;
                }
                  break;
                case 3: {
                    int count = 0;
                    for (pair<string, int> a : dict)
                    {
                        cout << a.first << " " << a.second << endl;
                        count++;
                        if (count == 30)
                            cout << "Вывести ещё 30 слов 1 - да 0 - нет";
                    }
                }
                  break;
                default:
                    cout << "Неизвестная команда" << endl;
                break;
            }
        }
        catch (const char* e) {
            cout << "Ошибка: " << e << "\n";
        }
        catch (const exception& e) {
            cout << "Ошибка: " << e.what() << "\n";
        }

    }
}
