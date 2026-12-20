#pragma once
#include "TDatLinInt.h"
class TDatLinIntZ : public TDatLinInt {
protected:
    double kZens = 0.2;
public:
    explicit TDatLinIntZ(IStorage& s);
    vector<pair<double, double>> GetFilteredPoints() const override;
};


