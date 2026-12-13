#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    ll n, a, b;
    cin >> n >> a >> b;

    string s;
    cin >> s;

    ll passed = 0;
    ll overseas_rank = 1;
    for (auto ch : s) {
        if (ch == 'a' && passed < a + b) {
            passed++;
            cout << "Yes\n";
            continue;
        }

        if (ch == 'b' && passed < a + b && overseas_rank <= b) {
            passed++;
            overseas_rank++;
            cout << "Yes\n";
            continue;
        }

        cout << "No\n";
    }
}
