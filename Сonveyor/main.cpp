#include <iostream>
#include <utility>
#include <algorithm>
#include <vector>

using namespace std;

void solve(const pair<int, int>& e, const pair<int, int>& x, 
    const vector<int>& a1, const vector<int>& a2, 
    const vector<int>& t1, const vector<int>& t2, long long& answer, vector<int>& path)
{
    int n = a1.size();

    vector<long long> dp1(n); //минимальная сумма времени на i-м этапе при условии, что закончили на 1-м конвейере
    vector<long long> dp2(n); //минимальная сумма времени на i-м этапе при условии, что закончили на 2-м конвейере

    vector<int> prev1(n); //с какого конвейера пришли на i-й этап при условии, что пришли на 1-й конвейер
    vector<int> prev2(n); //с какого конвейера пришли на i-й этап при условии, что пришли на 2-й конвейер

    dp1[0] = a1[0] + e.first;
    dp2[0] = a2[0] + e.second;

    for (int i = 1; i < n; ++i)
    {
        if (dp1[i - 1] <= dp2[i - 1] + t2[i - 1])
        {
            dp1[i] = dp1[i - 1] + a1[i];
            prev1[i] = 1;
        }
        else
        {
            dp1[i] = dp2[i - 1] + t2[i - 1] + a1[i];
            prev1[i] = 2;
        }

        if (dp2[i - 1] <= dp1[i - 1] + t1[i - 1])
        {
            dp2[i] = dp2[i - 1] + a2[i];
            prev2[i] = 2;
        }
        else
        {
            dp2[i] = dp1[i - 1] + t1[i - 1] + a2[i];
            prev2[i] = 1;
        }
    }

    int line;

    if (dp1[n - 1] + x.first <= dp2[n - 1] + x.second)
    {
        answer = dp1[n - 1] + x.first;
        line = 1;
    }
    else
    {
        answer = dp2[n - 1] + x.second;
        line = 2;
    }

    for (int i = n - 1; i >= 0; --i)
    {
        path[i] = line;

        if (i > 0)
        {
            line = (line == 1 ? prev1[i] : prev2[i]);
        }
    }
}


int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;

    pair<int, int> e;
    pair<int, int> x;

    cin >> e.first >> e.second;
    cin >> x.first >> x.second;

    vector<int> a1(n);
    vector<int> a2(n);
    vector<int> t1(n);
    vector<int> t2(n);

    for (int i = 0; i < n; ++i)
    {
        cin >> a1[i];
    }

    for (int i = 0; i < n; ++i)
    {
        cin >> a2[i];
    }

    for (int i = 0; i < n - 1; ++i)
    {
        cin >> t1[i];
    }

    for (int i = 0; i < n - 1; ++i)
    {
        cin >> t2[i];
    }

    long long answer;
    vector<int> path(n);

    solve(e, x, a1, a2, t1, t2, answer, path);

    cout << answer << "\n";

    for (auto& p: path) cout << p << " ";

    cout << "\n";


    return 0;
}