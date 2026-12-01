#include <bits/stdc++.h>
using namespace std;

long long cost(const vector<int> &positions, const long long d) {
    long long tot = 0;

    for (int i = 1; i < (int)positions.size(); i++)
        tot += abs(positions[i] - i * d);

    return tot;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int N;
    cin >> N;

    vector<int> positions(N);

    for (int &x : positions)
        cin >> x;

    long long L = 1, R = 1000000000LL;

    while (L < R) {
        const long long mid = L + (R - L) / 2;

        if (cost(positions, mid) > cost(positions, mid + 1))
            L = mid + 1;
        else
            R = mid;
    }

    cout << cost(positions, L) << '\n';

    return 0;
}
