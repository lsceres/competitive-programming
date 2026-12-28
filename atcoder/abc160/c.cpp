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
    ll k, n;
    read(k, n);

    vector<ll> a(n);
    for (auto& x : a) {
        read(x);
    }

    ll gap = -1;
    for (ll i = 1; i < n; i++) {
        dbg(a[i] - a[i - 1]);
        gap = max(gap, abs(a[i] - a[i - 1]));
    }
    gap = max(gap, abs((k - a[a.size() - 1]) + a[0]));

    println(k - gap);
}
