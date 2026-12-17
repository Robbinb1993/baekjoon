#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

class SegmentTree {
private:
    int n_;
    vector<long long> S_;

    void update(const int p, const long long v, const int L, const int R, const int idx) {
        if (L == R) {
            S_[idx] = v;
            return;
        }

        const int M = (L + R) / 2;

        if (p <= M)
            update(p, v, L, M, 2 * idx);
        else
            update(p, v, M + 1, R, 2 * idx + 1);

        S_[idx] = (S_[2 * idx] + S_[2 * idx + 1]) % MOD;
    }

    long long query(const int r, const int L, const int R, const int idx) const {
        if (R <= r)
            return S_[idx];

        const int M = (L + R) / 2;

        if (r <= M)
            return query(r, L, M, 2 * idx);

        return (S_[2 * idx] + query(r, M + 1, R, 2 * idx + 1)) % MOD;
    }

public:
    explicit SegmentTree(const int n) : n_(n), S_(2 * bit_ceil((unsigned)n), 0) {}

    void update(const int p, const long long v) { update(p, v, 0, n_ - 1, 1); }

    long long query(const int r) const { return r < 0 ? 0 : query(r, 0, n_ - 1, 1); }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    vector<SegmentTree> segmentTrees(11, SegmentTree(N));

    vector<pair<int, int>> V(N);
    for (int i = 0; i < N; i++) {
        int v;
        cin >> v;
        V[i] = {v, i};
    }

    sort(V.begin(), V.end(), [](const auto &a, const auto &b) {
        if (a.first != b.first)
            return a.first < b.first;

        return a.second > b.second;
    });

    long long ans = 0;

    for (int i = 0; i < N; i++) {
        auto [v, pos] = V[i];
        segmentTrees[0].update(pos, 1);
        if (pos == 0)
            continue;
        for (int j = 1; j < 11; j++) {
            int tot = segmentTrees[j - 1].query(pos - 1);
            segmentTrees[j].update(pos, tot);
            if (j == 10)
                ans = (ans + tot) % MOD;
        }
    }

    cout << ans << '\n';

    return 0;
}
