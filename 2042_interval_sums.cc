#include <bits/stdc++.h>
using namespace std;

class SegmentTree {
private:
    int n_;
    vector<long long> S_;

    void build(const vector<long long> &a, const int L, const int R, const int idx) {
        if (L == R) {
            S_[idx] = a[L];
            return;
        }

        const int M = (L + R) / 2;

        build(a, L, M, 2 * idx);
        build(a, M + 1, R, 2 * idx + 1);

        S_[idx] = S_[2 * idx] + S_[2 * idx + 1];
    }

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

        S_[idx] = S_[2 * idx] + S_[2 * idx + 1];
    }

    long long query(const int l, const int r, const int L, const int R, const int idx) const {
        if (l <= L && R <= r)
            return S_[idx];

        const int M = (L + R) / 2;
        long long sum = 0;

        if (l <= M)
            sum += query(l, r, L, M, 2 * idx);

        if (r > M)
            sum += query(l, r, M + 1, R, 2 * idx + 1);

        return sum;
    }

public:
    explicit SegmentTree(const vector<long long> &a) : n_((int)a.size()), S_(4 * n_, 0) {
        if (n_ > 0)
            build(a, 0, n_ - 1, 1);
    }

    void update(const int p, const long long v) { update(p, v, 0, n_ - 1, 1); }

    long long query(const int l, const int r) const { return query(l, r, 0, n_ - 1, 1); }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M, K;
    cin >> N >> M >> K;

    vector<long long> V(N);
    for (int i = 0; i < N; i++)
        cin >> V[i];

    SegmentTree ST(V);

    int Q = M + K;

    while (Q--) {
        int q, b;
        long long c;
        cin >> q >> b >> c;
        b--;

        if (q == 1) {
            ST.update(b, c);
        } else {
            c--;
            cout << ST.query(b, (int)c) << '\n';
        }
    }

    return 0;
}
