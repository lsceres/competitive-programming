#include <iostream>
#include <vector>
#include <string>
using namespace std;

typedef long long ll;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    ll n;
    cin >> n;

    vector<ll> p(n + 1), nxt(n + 1);
    for (ll i = 1; i <= n; ++i) {
        cin >> p[i];
    }

    for (ll step = 0; step < 18; ++step) {
        for (ll i = 1; i <= n; ++i) {
            nxt[i] = p[p[i]];
        }
        swap(p, nxt);
    }

    vector<ll> cnt(n + 1, 0);
    for (ll i = 1; i <= n; ++i) {
        cnt[p[i]]++;
    }

    ll ans = 0;
    for (ll i = 1; i <= n; ++i) {
        ans += cnt[i] * (cnt[i] - 1) / 2;
    }

    cout << ans << '\n';
}
