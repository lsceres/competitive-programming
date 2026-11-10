#include <bits/stdc++.h>
using namespace std;

using ull = unsigned long long;

int main()
{
    vector<vector<ull>> grid(21, vector<ull>(21, 0));
    grid[0][0] = 1;

    for (auto i = 0u; i < grid.size(); i++) {
        for (auto j = 0u; j < grid[i].size(); j++) {
            if (grid[i][j] != 0) {
                continue;
            }

            grid[i][j] =
                (i > 0 ? grid[i - 1][j] : 0) + (j > 0 ? grid[i][j - 1] : 0);
        }
    }

    cout << grid[20][20] << endl;
}
