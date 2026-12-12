#include <iostream>
#include <string>
using namespace std;

typedef long long ll;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    std::string s, t, u;
    cin >> s >> t >> u;

    if (u[0] != s[0] && u[0] != s[1]) {
        cout << "No\n";
        return 0;
    }

    if (u[1] != t[0] && u[1] != t[1]) {
        cout << "No\n";
        return 0;
    }

    cout << "Yes\n";
}
