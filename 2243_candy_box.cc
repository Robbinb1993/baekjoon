#include <bits/stdc++.h>
using namespace std;

constexpr int MAX_V = 1e6;

class SegmentTree {
private:
    int n_;
    vector<int> S_;

    void update(const int p, const int v, const int L, const int R, const int idx) {
        S_[idx] += v;

        if (L == R)
            return;

        const int M = (L + R) / 2;

        if (p <= M)
            update(p, v, L, M, 2 * idx);
        else
            update(p, v, M + 1, R, 2 * idx + 1);
    }

    int queryAndRemove(const int rem, const int L, const int R, const int idx) {
        S_[idx]--;

        if (L == R)
            return L;

        const int M = (L + R) / 2;

        if (S_[2 * idx] >= rem)
            return queryAndRemove(rem, L, M, 2 * idx);
        else
            return queryAndRemove(rem - S_[2 * idx], M + 1, R, 2 * idx + 1);
    }

public:
    explicit SegmentTree(const int N) : n_(N), S_(2 * bit_ceil((unsigned)N), 0) {}

    void update(const int p, const int v) { update(p, v, 0, n_ - 1, 1); }

    int queryAndRemove(const int K) { return queryAndRemove(K, 0, n_ - 1, 1); }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    SegmentTree ST(MAX_V + 1);

    int N;
    cin >> N;
    for (int i = 0; i < N; i++) {
        int q, B;
        cin >> q >> B;
        if (q == 1) {
            cout << ST.queryAndRemove(B) << '\n';
        } else {
            int C;
            cin >> C;

            ST.update(B, C);
        }
    }

    return 0;
}
