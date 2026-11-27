#include <iostream>
#include <vector>
#include <algorithm>
#include <string>

using namespace std;

int longestCommonSubsequence(string text1, string text2) 
{
    if (text1.size() < text2.size())
    {
        swap(text1, text2);
    }

    int n = text1.size();
    int m = text2.size();

    vector<int> dp(m + 1, 0);

    for (int i = 1; i <= n; ++i)
    {
        int prev = 0;

        for (int j = 1; j <= m; ++j)
        {
            int old = dp[j];

            if (text1[i - 1] == text2[j - 1])
            {
                dp[j] = prev + 1;
            }
            else
            {
                dp[j] = max(dp[j], dp[j - 1]);
            }
            prev = old;
        }
    }

    return dp[m];
}

void longestCommonSubsequence_debug(string text1, string text2) 
{
    if (text1.size() > text2.size())
    {
        swap(text1, text2);
    }

    int n = text1.size();
    int m = text2.size();

    vector<vector<int>> dp(n + 1, vector<int>(m + 1));

    for (int i = 0; i < n; ++i)
    {
        dp[i][0] = 0;
    }

    for (int j = 0; j < m; ++j)
    {
        dp[0][j] = 0;
    }

    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            if (text1[i - 1] != text2[j - 1])
            {
                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
            }
            else
            {
                dp[i][j] = dp[i - 1][j - 1] + 1;
            }
        }
    }

    for (int i = 0; i <= n; ++i)
    {
        for (int j = 0; j <= m; ++j)
        {
            cout << dp[i][j] << " ";
        }

        cout << "\n";
    }

    cout << "\n";

    cout << "LCS (" << text1 << ", " << text2 << ") = " << dp[n][m] << "\n";
}

int main()
{
    string text1;
    string text2;

    cin >> text1 >> text2;

    int answer = longestCommonSubsequence(text1, text2);

    cout << "\n";

    cout << "LCS (" << text1 << ", " << text2 << ") = " << answer << "\n";

    cout << "\n";

    cout << "Матрица dp" << "\n";
    longestCommonSubsequence_debug(text1, text2);

    return 0;
}