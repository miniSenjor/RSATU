#include "TPerson.h"

#include <string>
#include <fstream>
#include <vector>

using namespace std;

string TPerson::toUp(string s)
{
    for (char& c : s)
        c = toupper(static_cast<unsigned char>(c));
    return s;
}
string TPerson::toLow(string s)
{
    for (char& c : s)
        c = tolower(static_cast<unsigned char>(c));
    return s;
}
string TPerson::FullData()
{
    return fam + " " + name + " " + otch;
}
void TPerson::SetFam(string f)
{
    fam = toUp(f);
}
void TPerson::SetName(string n)
{
    name = toLow(n);
}
void TPerson::SetOtch(string o)
{
    otch = toLow(o);
}
TPerson::TPerson(ifstream& file)
{
    string f, n, o;
    if (file >> f >> n >> o)
    {
        SetFam(f);
        SetName(n);
        SetOtch(o);
    }
    else
        throw runtime_error("Не удалось прочитать данные человека из файла");
}
TPerson::TPerson(string f, string n, string o)
{
    SetFam(f);
    SetName(n);
    SetOtch(o);
}
void TPerson::WriteData(ofstream& file)
{
    if (file.is_open())
        file << FullData() << endl;
    else
        throw runtime_error("Не удалось открыть файл");
}