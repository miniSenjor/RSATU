#include "TDat.h"
#include "IStorage.h"

void TDat::UpdateRange() {
    if (storage.Count() == 0) {
        xmin = xmax = ymin = ymax = 0;
        return;
    }
    ymin = ymax = storage.GetY(0);
    for (int i = 1; i < storage.Count(); i++) {
        double y = storage.GetY(i);
        if (y < ymin) ymin = y;
        if (y > ymax) ymax = y;
    }
    xmin = storage.GetX(0);
    xmax = storage.GetX(storage.Count() - 1);
}
//требует явного создания объекта
TDat::TDat(IStorage& s) : storage(s), xmin(0), xmax(0), ymin(0), ymax(0) {}
TDat::~TDat() = default;
void TDat::AddPoint(double x, double y) {
    storage.Insert(x, y);
    UpdateRange();
}
void TDat::RemoveAll() { storage.Clear(); UpdateRange(); }
int TDat::GetCount() const { return storage.Count(); }
double TDat::GetX(int i) const { return storage.GetX(i); }
double TDat::GetY(int i) const { return storage.GetY(i); }
double TDat::GetValue(double x) const {
    for (int i = 0; i < storage.Count(); i++)
        if (fabs(storage.GetX(i) - x) < 1e-12) return storage.GetY(i);
    return 0.0;
}
double TDat::GetXmin() const { return xmin; }
double TDat::GetXmax() const { return xmax; }
double TDat::GetYmin() const { return ymin; }
double TDat::GetYmax() const { return ymax; }
vector<pair<double, double>> TDat::GetFilteredPoints() const {
    vector<pair<double, double>> res;
    for (int i = 0; i < storage.Count(); i++)
        res.push_back({ storage.GetX(i), storage.GetY(i) });
    return res;
}
