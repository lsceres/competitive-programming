#include <iostream>
#include <unordered_set>
#include <string>
using namespace std;

typedef long long ll;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    std::unordered_set<char> chars;
    std::string s;
    cin >> s;
    for (auto ch : s) {
        chars.insert(ch);
    }

    for (auto ch : chars) {
        cout << ch;
    }
    cout << "\n";
}
