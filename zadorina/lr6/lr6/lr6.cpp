#include <iostream>
#include <map>
#include <string>
#include <fstream>
#include <algorithm>
#include <windows.h>
#include <vector>

using namespace std;

class WordDictionary {
private:
    map<string, int> dict;

public:
    WordDictionary(){}
    void loadFromFile(const string& filename) {
        ifstream file(filename);
        if (!file.is_open()) {
            throw runtime_error("Не удалось открыть файл");
        }

        dict.clear();
        string word;
        // Правильное чтение из файла (без дублирования последнего слова)
        while (file >> word) {
            dict[word]++;
        }
        file.close();
    }

    // 1. Поиск слова в словаре
    void searchWord(const string& word) const {
        auto it = dict.find(word);
        int count = (it != dict.end()) ? it->second : 0;
        cout << word << " встречается " << count << " раз\n";
    }

    // 2. Сортировка и вывод
    void sortAndPrint(int criteria, int order) const {
        if (dict.empty()) {
            cout << "Словарь пуст.\n";
            return;
        }

        // Копируем map в vector для сортировки
        vector<pair<string, int>> vec(dict.begin(), dict.end());

        if (criteria == 1) { // По алфавиту
            if (order == 1) {
                // map уже хранит элементы в алфавитном порядке по возрастанию
            }
            else {
                sort(vec.begin(), vec.end(), [](const auto& a, const auto& b) {
                    return a.first > b.first; // По убыванию
                    });
            }
        }
        else { // По частоте
            sort(vec.begin(), vec.end(), [order](const auto& a, const auto& b) {
                if (a.second != b.second) {
                    return (order == 1) ? (a.second < b.second) : (a.second > b.second);
                }
                return a.first < b.first; // Если частоты равны, сортируем по алфавиту
                });
        }

        for (const auto& p : vec) {
            cout << p.first << " " << p.second << endl;
        }
    }

    // 3. Вывод словаря (с пагинацией)
    void printDictionary() const {
        if (dict.empty()) {
            cout << "Словарь пуст.\n";
            return;
        }

        int count = 0;
        for (const auto& p : dict) {
            cout << p.first << " " << p.second << endl;
            count++;
            if (count % 30 == 0) {
                cout << "Вывести ещё 30 слов? 1 - да, 0 - нет: ";
                int yesNo;
                cin >> yesNo;
                if (yesNo == 0) break;
            }
        }
    }

    // 4. Самое частое слово
    void printMostFrequent() const {
        if (dict.empty()) {
            cout << "Словарь пустой.\n";
            return;
        }

        int maxCount = 0;
        string maxWord;

        for (const auto& p : dict) {
            if (p.second > maxCount) {
                maxCount = p.second;
                maxWord = p.first;
            }
        }
        cout << "Самое частое слово: " << maxWord << " (встречается " << maxCount << " раз)\n";
    }

    // 5. Самые редкие слова
    void printRarest() const {
        if (dict.empty()) {
            cout << "Словарь пустой.\n";
            return;
        }

        int minCount = INT_MAX;
        // Сначала находим минимальную частоту
        for (const auto& p : dict) {
            if (p.second < minCount) {
                minCount = p.second;
            }
        }

        cout << "Самые редкие слова (встречаются " << minCount << " раз):\n";
        for (const auto& p : dict) {
            if (p.second == minCount) {
                cout << p.first << endl;
            }
        }
    }

    // 6. Вывод слов на букву
    void printWordsByLetter(char c) const {
        bool hasWord = false;
        for (const auto& p : dict) {
            if (!p.first.empty() && p.first[0] == c) {
                cout << p.first << endl;
                hasWord = true;
            }
        }
        if (!hasWord) {
            cout << "Слов на букву '" << c << "' нет.\n";
        }
    }
};

int main()
{
	SetConsoleOutputCP(1251);
	string fileName;

    WordDictionary myDict;
    map<string, int> dict;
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
                while (sort1 != 1 || sort1 != 2) {
                    cout << "Сортировка 1 - по алфавиту \n2 - по частоте";
                    cin >> sort1;
                }
                while (sort2 != 1 || sort2 != 2) {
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
