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

    ll n, k;
    read(n, k);

    vector<ll> balls(n);
    for (auto& b : balls) {
        read(b);
    }

    ll result = 0;
    for (auto x : balls) {
        ll a = abs(x - 0);
        ll b = abs(x - k);

        result += 2 * min({a, b});
    }

    println(result);
}
