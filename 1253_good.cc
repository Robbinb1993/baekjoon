#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    vector<int> V(N);
    for (int i = 0; i < N; i++) {
        cin >> V[i];
    }
    sort(V.begin(), V.end());

    int ans = 0;

    for (int i = 0; i < N; i++) {
        int l = 0;
        int r = N - 1;

        while (l < r) {
            if (l == i) {
                l++;
                continue;
            }
            if (r == i) {
                r--;
                continue;
            }

            if (V[l] + V[r] == V[i]) {
                ans++;
                break;
            }
            if (V[l] + V[r] > V[i])
                r--;
            else
                l++;
        }
    }

    cout << ans << endl;

    return 0;
}
