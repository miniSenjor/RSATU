#include "WordDictionary.h"
#include <iostream>

void WordDictionary::loadFromFile(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        throw runtime_error("Не удалось открыть файл");
    }

    dict.clear();
    string word;
    while (file >> word) {
        dict[word]++;
    }
    file.close();
}

void WordDictionary::searchWord(const string& word) const {
    auto it = dict.find(word);
    int count = (it != dict.end()) ? it->second : 0;
    cout << word << " встречается " << count << " раз\n";
}

void WordDictionary::sortAndPrint(int criteria, int order) const {
    if (dict.empty()) {
        cout << "Словарь пуст.\n";
        return;
    }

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
void WordDictionary::printDictionary() const {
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
void WordDictionary::printMostFrequent() const {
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
void WordDictionary::printRarest() const {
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
void WordDictionary::printWordsByLetter(char c) const {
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