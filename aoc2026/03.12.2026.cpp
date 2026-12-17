#include <vector>
#include <string>
#include <iostream>
using namespace std;

vector<vector<char>> load_grid()
{
    vector<vector<char>> grid;
    string line;
    while (getline(cin, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty()) {
            continue;
        }
        grid.emplace_back(line.begin(), line.end());
    }
    return grid;
}

int main()
{
    auto grid = load_grid();

    int H = grid.size();
    int W = grid[0].size();

    vector<pair<int, int>> pts;
    for (int r = 0; r < H; r++) {
        for (int c = 0; c < W; c++) {
            if (grid[r][c] == '#') {
                pts.emplace_back(r, c);
            }
        }
    }

    int result = 0;
    for (auto [r1, c1] : pts) {
        for (auto [r2, c2] : pts) {
            int dr = r2 - r1;
            int dc = c2 - c1;
            if (dr < 0 || dc <= 0) {
                continue;
            }

            int r3 = r2 + dc, c3 = c2 - dr;
            int r4 = r1 + dc, c4 = c1 - dr;

            if (r3 >= 0 && r3 < H && c3 >= 0 && c3 < W && r4 >= 0 && r4 < H &&
                c4 >= 0 && c4 < W && grid[r3][c3] == '#' &&
                grid[r4][c4] == '#') {
                result++;
            }
        }
    }

    cout << result << "\n";
}
