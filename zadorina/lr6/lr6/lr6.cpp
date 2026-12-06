#include <iostream>
#include <map>
#include <string>
#include <fstream>
#include <algorithm>
#include <windows.h>
#include <vector>
#include "WordDictionary.h"

using namespace std;

int main()
{
	SetConsoleOutputCP(1251);
	string fileName;

    WordDictionary myDict;
	while (true) {
		cout << "Введите название файла ";
		//cin.ignore();
		//getline(cin, fileName);
        cin >> fileName;
        try {
            myDict.loadFromFile(fileName);
            cout << "Файл успешно прочитан\n";
            break;
        }
        catch (const exception& e) {
            cout << "Ошибка: " << e.what() << "\nПопробуйте снова.\n";
        }
	}
    while (true)
    {
        cout << " 1 - поиск слова в словаре\n"
            << " 2 - сортировка\n"
            << " 3 - вывод словаря\n"
            << " 4 - самое частое слово\n"
            << " 5 - самые редкие слова\n"
            << " 6 - вывод слов на букву\n"
            << " 0 - Выход\n"
            << "Выбор: ";

        int choice;
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Введите число.\n";
            continue;
        }

        switch (choice) {
            case 1: {
                cout << "Введите слово ";
                string s;
                cin >> s;
                myDict.searchWord(s);
                break;
            }
            case 2: {
                int sort1 = 0, sort2 = 0;
                while (sort1 < 1 && sort1 > 2) {
                    cout << "Сортировка 1 - по алфавиту \n2 - по частоте";
                    cin >> sort1;
                }
                while (sort2 < 1 && sort2 > 2) {
                    cout << "Сортировка 1 - по возрастанию \n2 - по убыванию";
                    cin >> sort2;
                }
                myDict.sortAndPrint(sort1, sort2);
                break;
            }
            case 3: {
                myDict.printDictionary();
                break;
            }
            case 4: {
                myDict.printMostFrequent();
                break;
            }
            case 5: {
                myDict.printRarest();
                break;
            }
            case 6: {
                cout << "Введите букву: ";
                char c;
                cin >> c;
                myDict.printWordsByLetter(c);
                break;
            }
            case 0:
                return 0;
            default:
                cout << "Неизвестная команда" << endl;
            break;
        }
    }
}
