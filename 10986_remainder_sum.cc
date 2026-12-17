#include <bits/stdc++.h>
using namespace std;

constexpr int MAXM = 1000;

int ctr[MAXM];

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    ctr[0] = 1;

    int N, M;
    cin >> N >> M;

    long long ans = 0;
    int rem = 0;

    for (int i = 0; i < N; i++) {
        int v;
        cin >> v;

        rem = (rem + v) % M;
        ans += ctr[rem]++;
    }

    cout << ans << endl;

    return 0;
}
