#include <bits/stdc++.h>
#include <climits>
using namespace std;
namespace r = ranges;
namespace v = views;

using ll = long long;
using ull = unsigned long long;
using ld = long double;
__extension__ using i128 = __int128;
__extension__ using u128 = unsigned __int128;

// clang-format off
namespace io {
template <class T> concept range_like = ranges::range<T> && !convertible_to<T, string_view>;
template <class T> concept tuple_like = !range_like<T> && requires { typename tuple_size<remove_cvref_t<T>>::type; };

template <class T> void read_one(T& x) {
    if constexpr (same_as<T, i128>) {
        string s; cin >> s;
        bool neg = !s.empty() && s[0] == '-';
        x = 0;
        for (size_t i = neg; i < s.size(); ++i) x = x * 10 + (s[i] - '0');
        if (neg) x = -x;
    } else if constexpr (range_like<T>) {
        for (auto& e : x) read_one(e);
    } else if constexpr (tuple_like<T>) {
        apply([](auto&... e) { (read_one(e), ...); }, x);
    } else {
        cin >> x;
    }
}
template <class... A> void read(A&... a) { (read_one(a), ...); }

template <class T> void write_one(ostream& os, const T& x) {
    if constexpr (same_as<remove_cvref_t<T>, i128>) {
        if (x == 0) { os << '0'; return; }
        u128 u = x < 0 ? (os << '-', -static_cast<u128>(x)) : static_cast<u128>(x);
        string s;
        while (u) { s += char('0' + u % 10); u /= 10; }
        ranges::reverse(s);
        os << s;
    } else if constexpr (range_like<T>) {
        int i = 0;
        for (const auto& e : x) { if (i++) os << ' '; write_one(os, e); }
    } else if constexpr (tuple_like<T>) {
        int i = 0;
        apply([&](const auto&... e) { (((i++ ? (void)(os << ' ') : (void)0), write_one(os, e)), ...); }, x);
    } else {
        os << x;
    }
}
template <class... A> void print(const A&... a) {
    if constexpr (sizeof...(A)) { int i = 0; (((i++ ? (void)(cout << ' ') : (void)0), write_one(cout, a)), ...); }
}
template <class... A> void println(const A&... a) { print(a...); cout << '\n'; }

#ifdef LOCAL
template <class T> void dbg_one(const T& x) {
    if constexpr (range_like<T>) {
        cerr << '['; int i = 0;
        for (const auto& e : x) { if (i++) cerr << ", "; dbg_one(e); }
        cerr << ']';
    } else if constexpr (tuple_like<T>) {
        cerr << '('; int i = 0;
        apply([&](const auto&... e) { (((i++ ? (void)(cerr << ", ") : (void)0), dbg_one(e)), ...); }, x);
        cerr << ')';
    } else if constexpr (same_as<remove_cvref_t<T>, char>) {
        cerr << '\'' << x << '\'';
    } else if constexpr (convertible_to<T, string_view>) {
        cerr << '"' << x << '"';
    } else {
        write_one(cerr, x);
    }
}
template <class... A> void dbg(const char* s, const A&... a) {
    cerr << '[' << s << "] = ";
    int i = 0; (((i++ ? (void)(cerr << ", ") : (void)0), dbg_one(a)), ...);
    cerr << '\n';
}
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

void solve()
{
    string s;
    read(s);

    ll result = 0;

    string a = s;
    for (ll i = 1; i < a.size(); i++) {
        if (a[i - 1] == '0') {
            if (a[i] == '0') {
                result++;
                a[i] = '1';
            }
        }
        else {
            if (a[i] == '1') {
                result++;
                a[i] = '0';
            }
        }
    }

    a = s;
    ll repaints = 1;
    a[0] = a[0] == '0' ? '1' : '0';
    for (ll i = 1; i < a.size(); i++) {
        if (a[i - 1] == '0') {
            if (a[i] == '0') {
                repaints++;
                a[i] = '1';
            }
        }
        else {
            if (a[i] == '1') {
                repaints++;
                a[i] = '0';
            }
        }
    }

    println(min(result, repaints));
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    ll t = 1;
    //read(t);
    while (t--) {
        solve();
    }
}
