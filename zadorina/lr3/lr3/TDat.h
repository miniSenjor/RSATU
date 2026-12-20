#pragma once

#include "IStorage.h"

class TDat {
protected:
    IStorage& storage;
    double xmin, xmax, ymin, ymax;
public:
    void UpdateRange();
    //требует явного создания объекта
    explicit TDat(IStorage& s);
    virtual ~TDat();
    virtual void AddPoint(double x, double y);
    void RemoveAll();
    int GetCount() const;
    double GetX(int i) const;
    double GetY(int i) const;
    virtual double GetValue(double x) const;
    double GetXmin() const;
    double GetXmax() const;
    double GetYmin() const;
    double GetYmax() const;
    virtual vector<pair<double, double>> GetFilteredPoints() const;
};
