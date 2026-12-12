#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
using namespace std;

typedef long long ll;

int main()
{
    ll N;
    ll K;
    cin >> N >> K;

    vector<ll> A(N);
    for (auto& x : A) {
        cin >> x;
    }

    auto count_less = [&](ll m) {
        vector<ll> P(N + 1, 0);
        for (ll i = 0; i < N; ++i) {
            P[i + 1] = P[i] + (A[i] - m);
        }

        auto vals = P;
        sort(vals.begin(), vals.end());
        vals.erase(unique(vals.begin(), vals.end()), vals.end());

        vector<ll> bit(vals.size() + 1, 0);
        ll inv = 0;
        for (ll i = 0; i <= N; ++i) {
            ll r =
                lower_bound(vals.begin(), vals.end(), P[i]) - vals.begin() + 1;
            ll leq = 0;
            for (ll x = r; x > 0; x -= x & -x) {
                leq += bit[x];
            }
            inv += i - leq;
            for (ll x = r; x < (ll)bit.size(); x += x & -x) {
                bit[x]++;
            }
        }
        return inv;
    };

    ll lo = *min_element(A.begin(), A.end());
    ll hi = *max_element(A.begin(), A.end());
    while (lo < hi) {
        ll mid = lo + (hi - lo + 1) / 2;
        if (count_less(mid) <= K - 1) {
            lo = mid;
        }
        else {
            hi = mid - 1;
        }
    }
    cout << lo << '\n';
}
