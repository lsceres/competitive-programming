#include <iostream>
#include <string>
using namespace std;

typedef long long ll;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    ll n;
    std::string s;
    cin >> n >> s;

    int k = count(s.begin(), s.end(), '1');

    int curr = 0;
    for (int i = 0; i < k; ++i) {
        if (s[i] == '1') {
            ++curr;
        }
    }

    int max_ones = curr;
    for (int i = k; i < n; ++i) {
        curr += (s[i] == '1') - (s[i - k] == '1');
        max_ones = max(max_ones, curr);
    }

    cout << (k - max_ones) << '\n';
}
