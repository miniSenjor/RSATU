#include <iostream>
#include <windows.h>
#include <vector>

using namespace std;

void InputVector(vector<int> &v)
{
    int x = 1;
    while (x)
    {
        cin >> x;
        if (x == 0)
            break;
        v.push_back(x);
    }
}

void Print(vector<int>& v)
{
    for (int x : v)
        cout << x << " ";
    cout << endl;
}

vector<int> lcs(const vector<int>& a, const vector<int>& b)
{
    int n = a.size();
    int m = b.size();

    // dp[i][j] — длина LCS для a[0..i-1] и b[0..j-1]
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));

    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; j++)
        {
            if (a[i - 1] == b[j - 1])
                dp[i][j] = dp[i - 1][j - 1] + 1;
            else
                dp[i][j] = max(dp[i][j - 1], dp[i - 1][j]);
        }

    vector<int> res;
    int i = n, j = m;
    while (i >= 1 && j>=1)
    {
        if (a[i-1] == b[j-1])
        {
            res.push_back(a[i-1]);
            i--;
            j--;
        }
        else
        {
            if (dp[i][j - 1] > dp[i - 1][j])
                j--;
            else
                i--;
        }
    }
    reverse(res.begin(), res.end());
    return res;
}

int main()
{
    SetConsoleOutputCP(1251);
    vector<int> b, g;
    cout << "Введите последовательность болтов (0 конец последовательности)" << endl;
    InputVector(b);
    cout << "Введите последовательность гаек (0 конец последовательности)" << endl;
    InputVector(g);

    vector<int> ans = lcs(b, g);

    cout << "Болты и гайки: ";
    Print(ans);
}
