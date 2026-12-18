#include <bits/stdc++.h>
using namespace std;

constexpr int MOD = 1e9 + 7;

long long modpow(long long a, long long b) {
    long long res = 1;
    while (b > 0) {
        if (b & 1)
            res = (res * a) % MOD;
        a = (a * a) % MOD;
        b >>= 1;
    }
    return res;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    vector<int> V(N);

    for (int i = 0; i < N; i++)
        cin >> V[i];

    sort(V.begin(), V.end());

    long long ans = 0;

    for (int i = 0; i < int(V.size()); i++) {
        if (i) {
            ans = (ans + (V[i] * (modpow(2, i) - 1))) % MOD;
        }
        if (i + 1 < int(V.size())) {
            int rem = int(V.size()) - i - 1;
            ans = ((ans - V[i] * (modpow(2, rem) - 1)) % MOD + MOD) % MOD;
        }
    }

    cout << ans << '\n';

    return 0;
}
