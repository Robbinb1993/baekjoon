#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, K;
    cin >> N >> K;

    int prv;
    cin >> prv;

    vector<int> V;

    for (int i = 1; i < N; i++) {
        int curr;
        cin >> curr;

        V.push_back(curr - prv);

        prv = curr;
    }

    sort(V.begin(), V.end());

    long long ans = 0;

    for (int i = 0; i < N - K; i++)
        ans += V[i];

    cout << ans << endl;

    return 0;
}
