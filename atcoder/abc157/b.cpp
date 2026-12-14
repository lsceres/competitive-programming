#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

// clang-format off
namespace io {
template <class... A> void read(A&... a) { (cin >> ... >> a); }
template <class... A> void print(const A&... a) { if constexpr (sizeof...(A)) { int i = 0; ((cout << (i++ ? " " : "") << a), ...); } }
template <class... A> void println(const A&... a) { print(a...); cout << '\n'; }
#ifdef LOCAL
template <class... A> void dbg(const char* s, const A&... a) { cerr << '[' << s << "] = "; int i = 0; ((cerr << (i++ ? ", " : "") << a), ...); cerr << '\n'; }
#endif
}
#define read(...) io::read(__VA_ARGS__)
#define print(...) io::print(__VA_ARGS__)
#define println(...) io::println(__VA_ARGS__)
#ifdef LOCAL
#define dbg(...) io::dbg(#__VA_ARGS__, __VA_ARGS__)
#else
#define dbg(...) ((void)0)
#endif
// clang-format on

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    vector<vector<bool>> grid(3, vector<bool>(3, false));
    unordered_map<ll, pair<ll, ll>> map;

    for (ll i = 0; i < 3; i++) {
        for (ll j = 0; j < 3; j++) {
            ll x;
            read(x);

            map[x] = {i, j};
        }
    }

    ll n;
    read(n);

    for (auto i = 0; i < n; i++) {
        ll x;
        read(x);

        if (auto it = map.find(x); it != map.end()) {
            auto [r, c] = it->second;
            grid[r][c] = true;
        }
    }

    if (grid[0][0] && grid[1][0] && grid[2][0]) {
        println("Yes");
        return 0;
    }

    if (grid[0][1] && grid[1][1] && grid[2][1]) {
        println("Yes");
        return 0;
    }

    if (grid[0][2] && grid[1][2] && grid[2][2]) {
        println("Yes");
        return 0;
    }

    if (grid[0][0] && grid[0][1] && grid[0][2]) {
        println("Yes");
        return 0;
    }

    if (grid[1][0] && grid[1][1] && grid[1][2]) {
        println("Yes");
        return 0;
    }

    if (grid[2][0] && grid[2][1] && grid[2][2]) {
        println("Yes");
        return 0;
    }

    if (grid[0][0] && grid[1][1] && grid[2][2]) {
        println("Yes");
        return 0;
    }

    if (grid[0][2] && grid[1][1] && grid[2][0]) {
        println("Yes");
        return 0;
    }

    println("No");
}
