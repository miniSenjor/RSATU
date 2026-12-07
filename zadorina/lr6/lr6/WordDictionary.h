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
    vector<pair<string, int>> sortV;
    bool isLetter(char c);

public:
    WordDictionary() {}
    void loadFromFile(const string& filename);

    void searchWord(const string& word) const;

    void sortAndPrint(int criteria, int order) const;

    void printDictionary() const;

    void printMostFrequent() const;

    void printRarest() const;

    void printWordsByLetter(char c) const;
};