#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;

unordered_map<ull, ull> length;

ull chain_length(ull n)
{
    if (length.contains(n)) {
        return length[n];
    }
    else {
        if (n % 2 == 0) {
            length[n] = 1 + chain_length(n / 2);
            return length[n];
        }
        else {
            length[n] = 1 + chain_length(3 * n + 1);
            return length[n];
        }
    }
}

int main()
{
    ull max_chain = 0;
    ull result = 0;
    length[1] = 1;
    for (ull i = 2; i < 1'000'000; i++) {
        ull len = chain_length(i);
        if (max_chain < len) {
            max_chain = len;
            result = i;
        }
    }
    cout << result << endl;
}
