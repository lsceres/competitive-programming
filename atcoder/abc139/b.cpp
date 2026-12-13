#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    ll a, b;
    cin >> a >> b;

    ll res = 0;
    while (((res - 1) * (a - 1)) + a < b) {
        res++;
    }

    cout << res << "\n";
}
