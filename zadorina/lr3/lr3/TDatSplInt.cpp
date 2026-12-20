#include "TDatSplInt.h"

double TDatSplInt::Lagrange4(const vector<pair<double, double>>& pts, int i0, double x) const {
    double res = 0.0;
    for (int i = 0; i < 4; i++) {
        double xi = pts[i0 + i].first;
        double yi = pts[i0 + i].second;
        double term = yi;
        for (int j = 0; j < 4; j++) {
            if (i == j) continue;
            double xj = pts[i0 + j].first;
            term *= (x - xj) / (xi - xj);
        }
        res += term;
    }
    return res;
}
TDatSplInt::TDatSplInt(IStorage& s) : TDat(s) {}
double TDatSplInt::GetValue(double x) const {
    auto pts = this->GetFilteredPoints();
    int n = (int)pts.size();
    if (n == 0) return 0.0;
    if (n == 1)
        return (fabs(pts[0].first - x) < 1e-12) ? pts[0].second : 0.0;
    for (auto& p : pts)
        if (fabs(p.first - x) < 1e-12) return p.second;
    int idx = -1;
    for (int i = 0; i + 1 < n; i++) {
        if (x >= pts[i].first && x <= pts[i + 1].first) { idx = i; break; }
    }
    if (idx < 0) return 0.0;
    if (n < 4) {
        double t = (x - pts[idx].first) / (pts[idx + 1].first - pts[idx].first);
        return pts[idx].second + t * (pts[idx + 1].second - pts[idx].second);
    }
    int i0 = idx - 1;
    int i3 = idx + 2;
    if (i0 < 0) { i0 = 0; i3 = 3; }
    if (i3 >= n) { i3 = n - 1; i0 = i3 - 3; }
    return Lagrange4(pts, i0, x);
}