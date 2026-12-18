#include <iostream>
#include <vector>
#include <random>
#include <limits>
#include <windows.h>
#include <algorithm>
#include <fstream>

using namespace std;

int main()
{
	/*random_device rd;
	mt19937 gen(rd());
	uniform_int_distribution<> dist(1, 200);
	for (int i = 0; i < 50; i++)
		cout << dist(gen) << endl;*/
	SetConsoleOutputCP(1251);
	SetConsoleCP(1251);

	while (true) {
		cout << "Введите название файла ";
		string fileName;
		cin >> fileName;
		ifstream file(fileName);
		if (!file.is_open()) {
			cout << "не удалось открыть файл" << endl;
			continue;
		}

		int maxLenI = 0;
		int x;
		vector<int> a;
		while (true) {
			if (!(file >> x))
				continue;
			if (x)
				a.push_back(x);
			else
				break;
		}
		file.close();
		/*cout << "Введите последовательность чисел до 0" << endl;
		int maxLenI = 0;
		int x;
		vector<int> a;
		while (true) {
			if (!(cin >> x)) {
				cin.clear();
				cin.ignore((numeric_limits<streamsize>::max)(), '\n');
				continue;
			}
			if (x)
				a.push_back(x);
			else
				break;
		}*/

		/*cin >> x;
		while (x) {
			a.push_back(x);
			cin >> x;
		}*/
		//len, index
		cout << "Последовательность:" << endl;
		for (int k : a)
			cout << k << " ";
		cout << endl;

		if (a.size() == 0) {
			cout << "Последовательность пустая" << endl;
			continue;
		}
		vector<pair<int, int>> dp(a.size());
		dp[0] = { 1, -1 };
		for (int i = 1; i < dp.size(); i++) {
			dp[i].second = -1;
			int pred = -1;
			int maxC = 1;
			for (int j = 0; j < i; j++) {
				if (a[i] > a[j] && maxC < dp[j].first + 1) {
					maxC = dp[j].first + 1;
					dp[i].first = maxC;
					pred = j;
				}
			}
			dp[i].first = maxC;
			dp[i].second = pred;
			if (dp[maxLenI].first < maxC)
				maxLenI = i;
		}

		vector<int> ans;
		while (maxLenI > -1) {
			ans.push_back(a[maxLenI]);
			maxLenI = dp[maxLenI].second;
		}
		reverse(ans.begin(), ans.end());
		cout << "Максимальная возрастающая подпоследовательнсоть:" << endl;
		for (int c : ans)
			cout << c << " ";
		cout << endl;
		cout << "Длина подпоследовательности " << ans.size() << endl;
	}
}