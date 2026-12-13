#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    ll n, m, c;
    cin >> n >> m >> c;

    vector<ll> b(m);
    for (auto& x : b) {
        cin >> x;
    }

    ll answer = 0;
    for (ll i = 0; i < n; i++) {
        ll result = 0;
        for (ll j = 0; j < m; j++) {
            ll a;
            cin >> a;
            result += a * b[j];
        }
        result += c;

        if (result > 0) {
            answer++;
        }
    }

    cout << answer << "\n";
}
