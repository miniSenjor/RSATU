#pragma once
#include "TDatSplInt.h"
class TDatSplIntZ : public TDatSplInt {
protected:
    double kZens = 0.2;
public:
    explicit TDatSplIntZ(IStorage& s);
    vector<pair<double, double>> GetFilteredPoints() const override;
};

