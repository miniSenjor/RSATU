#include "WordDictionary.h"
#include <iostream>

bool WordDictionary::isLetter(char c) {
    if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')) return true;

    unsigned char uc = static_cast<unsigned char>(c);
    // А-Я (192-223), а-я (224-255), а также Ё (168) и ё (184)
    if ((uc >= 192 && uc <= 255) || uc == 168 || uc == 184) return true;

    return false;
}

void WordDictionary::loadFromFile(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        throw runtime_error("Не удалось открыть файл");
    }

    dict.clear();
    string word;
    while (file >> word) {
        string filtered;
        for (char c : word) {
            if (isLetter(c)) {
                filtered += c;
            }
        }
        if (!filtered.empty()) {
            dict[filtered]++;
        }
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

    if (criteria == 1) {
        if (order == 1) {
        }
        else {
            sort(vec.begin(), vec.end(), [](const auto& a, const auto& b) {
                return a.first > b.first; // По убыванию
                });
        }
    }
    else {
        sort(vec.begin(), vec.end(), [order](const auto& a, const auto& b) {
            if (a.second != b.second) {
                return (order == 1) ? (a.second < b.second) : (a.second > b.second);
            }
            return a.first < b.first;
            });
    }

    for (const auto& p : vec) {
        cout << p.first << " " << p.second << endl;
    }
}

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

//Самое частое слово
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

//Самые редкие слова
void WordDictionary::printRarest() const {
    if (dict.empty()) {
        cout << "Словарь пустой.\n";
        return;
    }

    int minCount = INT_MAX;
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

//Вывод слов на букву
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