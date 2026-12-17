#include <iostream>
#include <vector>
#include <string>
using namespace std;

vector<string> load_lines()
{
    vector<string> grid;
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

int min_instructions(const string& s)
{
    int n = static_cast<int>(s.size());
    for (int p = 1; p <= n; ++p) {
        bool ok = true;
        for (int r = 0; r < p && ok; ++r) {
            char expected = 0;
            for (int i = r; i < n; i += p) {
                if (s[i] == '?') {
                    continue;
                }
                if (expected == 0) {
                    expected = s[i];
                }
                else if (expected != s[i]) {
                    ok = false;
                    break;
                }
            }
        }
        if (ok) {
            return p;
        }
    }
    return n;
}

int main()
{
    auto input = load_lines();
    long long total = 0;
    for (const auto& line : input) {
        total += min_instructions(line);
    }
    cout << total << '\n';
    return 0;
}
