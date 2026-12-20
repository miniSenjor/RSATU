#pragma once
#include "TDat.h"
class TDatSplInt : public TDat {
protected:
    //полином Лагранжа
    double Lagrange4(const vector<pair<double, double>>& pts, int i0, double x) const;
public:
    explicit TDatSplInt(IStorage& s);
    double GetValue(double x) const override;
};


