#include "TDatLinInt.h"

TDatLinInt::TDatLinInt(IStorage& s) : TDat(s) {}
double TDatLinInt::GetValue(double x) const {
    auto pts = this->GetFilteredPoints();
    if (pts.empty()) return 0.0;
    if (pts.size() == 1)
        return (fabs(pts[0].first - x) < 1e-12) ? pts[0].second : 0.0;
    for (auto& p : pts)
        if (fabs(p.first - x) < 1e-12) return p.second;
    for (size_t i = 0; i + 1 < pts.size(); i++) {
        if (x >= pts[i].first && x <= pts[i + 1].first) {
            double t = (x - pts[i].first) / (pts[i + 1].first - pts[i].first);
            return pts[i].second + t * (pts[i + 1].second - pts[i].second);
        }
    }
    return 0.0;
}