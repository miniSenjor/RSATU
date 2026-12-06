#pragma once
#include <string>
#include <fstream>
#include <vector>

using namespace std;

class TPerson
{
private:
    string fam;
    string name;
    string otch;
    string toUp(string s);
    string toLow(string s);
public:
    string FullData();
    void SetFam(string f);
    void SetName(string n);
    void SetOtch(string o);
    TPerson(ifstream& file);
    TPerson(string f, string n, string o);
    void WriteData(ofstream& file);
};