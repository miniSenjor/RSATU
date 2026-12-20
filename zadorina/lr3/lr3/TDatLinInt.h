#pragma once
#include "TDat.h"
class TDatLinInt : public TDat {
public:
    explicit TDatLinInt(IStorage& s);
    double GetValue(double x) const override;
};
