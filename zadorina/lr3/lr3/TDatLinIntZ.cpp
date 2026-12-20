#include "TDatLinIntZ.h"

TDatLinIntZ::TDatLinIntZ(IStorage& s) : TDatLinInt(s) {}
vector<pair<double, double>> TDatLinIntZ::GetFilteredPoints() const {
    auto all = TDat::GetFilteredPoints();
    int n = (int)all.size();
    if (n < 3) return all;

    double ymin = all[0].second, ymax = all[0].second;
    for (const auto& p : all) {
        if (p.second < ymin) ymin = p.second;
        if (p.second > ymax) ymax = p.second;
    }
    double diff = (ymax - ymin) * kZens;

    vector<pair<double, double>> res;
    res.push_back(all[0]);

    for (int i = 1; i < n - 1; i++) {
        double ym = all[i - 1].second;
        double y0 = all[i].second;
        double yp = all[i + 1].second;

        bool up = (y0 - yp > diff) && (y0 - ym > diff);
        bool down = (yp - y0 > diff) && (ym - y0 > diff);

        if (!up && !down) {
            res.push_back(all[i]);
        }
    }

    res.push_back(all[n - 1]);
    return res;
}