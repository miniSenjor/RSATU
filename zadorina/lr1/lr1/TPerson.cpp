#include "TPerson.h"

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
    string toUp(string s)
    {
        for (char& c : s)
            c = toupper(static_cast<unsigned char>(c));
        return s;
    }
    string toLow(string s)
    {
        for (char& c : s)
            c = tolower(static_cast<unsigned char>(c));
        return s;
    }
public:
    string FullData()
    {
        return fam + " " + name + " " + otch;
    }
    void SetFam(string f)
    {
        fam = toUp(f);
    }
    void SetName(string n)
    {
        name = toLow(n);
    }
    void SetOtch(string o)
    {
        otch = toLow(o);
    }
    TPerson(ifstream& file)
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
    TPerson(string f, string n, string o)
    {
        SetFam(f);
        SetName(n);
        SetOtch(o);
    }
    void WriteData(ofstream& file)
    {
        if (file.is_open())
            file << FullData() << endl;
        else
            throw runtime_error("Не удалось открыть файл");
    }
}