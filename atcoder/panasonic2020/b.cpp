#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    ll h, w;
    cin >> h >> w;

    if (h == 1 || w == 1) {
        cout << 1 << "\n";
        return 0;
    }

    ll h1 = h % 2 == 0 ? h / 2 : (h / 2) + 1;
    ll h2 = h / 2;
    ll w1 = w % 2 == 0 ? w / 2 : (w / 2) + 1;
    ll w2 = w / 2;

    cout << w1 * h1 + w2 * h2 << "\n";
}
