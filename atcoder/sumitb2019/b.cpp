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

    ll x = (n * 100 + 107) / 108;
    if (x * 108 / 100 != n) {
        cout << ":(\n";
    }
    else {
        cout << x << "\n";
    }
}
