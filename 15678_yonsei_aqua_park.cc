#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int N, D;
    cin >> N >> D;

    vector<long long> A(N), dp(N);

    for (auto &v : A)
        cin >> v;

    deque<int> dq;
    long long ans = LLONG_MIN;

    for (int i = N - 1; i >= 0; i--) {
        while (!dq.empty() && dq.front() > i + D)
            dq.pop_front();

        const long long best = dq.empty() ? 0LL : max(0LL, dp[dq.front()]);
        dp[i] = A[i] + best;

        while (!dq.empty() && dp[dq.back()] <= dp[i])
            dq.pop_back();

        dq.push_back(i);

        ans = max(ans, dp[i]);
    }

    cout << ans << '\n';

    return 0;
}
