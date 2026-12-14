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

    ll n;
    read(n);

    ll a = 0;
    ll b = 0;

    vector<ll> cards(n);
    for (auto& x : cards) {
        read(x);
    }

    sort(cards.begin(), cards.end());
    reverse(cards.begin(), cards.end());

    for (ll i = 0; i < n; i++) {
        if (i % 2 == 0) {
            a += cards[i];
        }
        else {
            b += cards[i];
        }
    }

    println(a - b);
}
