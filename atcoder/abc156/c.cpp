#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    ll n;
    cin >> n;

    vector<ll> x(n);
    for (auto& i : x) {
        cin >> i;
    }

    auto [m, M] = ranges::minmax(x);

    ll result = LLONG_MAX;
    for (ll p = m; p <= M; p++) {
        ll cost = 0;
        for (auto xi : x) {
            cost += (xi - p) * (xi - p);
        }

        result = min(result, cost);
    }

    cout << result << "\n";
}
