#include <bits/stdc++.h>
using namespace std;

const int BITS = 31;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int T;
    cin >> T;

    while (T--) {
        int N;
        cin >> N;

        vector<int> X(N + 1, 0);
        vector<unordered_set<int>> available(BITS + 1);

        for (int len = 1; len <= BITS; len++)
            available[len].insert(0);

        for (int i = 1; i <= N; i++) {
            int v;
            cin >> v;

            X[i] = X[i - 1] ^ v;

            for (int len = 1; len <= BITS; len++) {
                int mask = ~((1u << (BITS - len)) - 1);
                available[len].insert(X[i] & mask);
            }
        }

        int best = 0;
        for (int i = BITS - 1; i >= 0; i--) {
            int candidate = best | (1 << i);

            for (auto v : available[BITS - i]) {
                int target = candidate ^ v;

                if (available[BITS - i].count(target)) {
                    best = candidate;
                    break;
                }
            }
        }

        cout << best << '\n';
    }

    return 0;
}
