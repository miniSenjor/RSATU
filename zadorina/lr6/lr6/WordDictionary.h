#pragma once
#include <string>
#include <map>
#include <fstream>
#include <vector>
#include <algorithm>
using namespace std;

class WordDictionary {
private:
    map<string, int> dict;

public:
    WordDictionary() {}
    void loadFromFile(const string& filename);

    // 1. Поиск слова в словаре
    void searchWord(const string& word) const;

    // 2. Сортировка и вывод
    void sortAndPrint(int criteria, int order) const;

    // 3. Вывод словаря (с пагинацией)
    void printDictionary() const;

    // 4. Самое частое слово
    void printMostFrequent() const;

    // 5. Самые редкие слова
    void printRarest() const;

    // 6. Вывод слов на букву
    void printWordsByLetter(char c) const;
};