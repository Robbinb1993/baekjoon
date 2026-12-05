#include <bits/stdc++.h>
using namespace std;

const int mod = 1e9 + 7;

class SegmentTree {
public:
    struct Node {
        long long sum = 0;
        int count = 0;
    };

private:
    int n_;
    vector<Node> S_;

    static Node merge(const Node &a, const Node &b) { return {a.sum + b.sum, a.count + b.count}; }

    void update(const int p, const int L, const int R, const int idx) {
        if (L == R) {
            S_[idx].sum += p;
            S_[idx].count++;
            return;
        }

        const int M = (L + R) / 2;

        if (p <= M)
            update(p, L, M, 2 * idx);
        else
            update(p, M + 1, R, 2 * idx + 1);

        S_[idx] = merge(S_[2 * idx], S_[2 * idx + 1]);
    }

    Node query(const int l, const int r, const int L, const int R, const int idx) const {
        if (l <= L && R <= r)
            return S_[idx];

        const int M = (L + R) / 2;
        Node result;

        if (l <= M)
            result = merge(result, query(l, r, L, M, 2 * idx));

        if (r > M)
            result = merge(result, query(l, r, M + 1, R, 2 * idx + 1));

        return result;
    }

public:
    explicit SegmentTree(const int n) : n_(n), S_(4 * n) {}

    void update(const int p) { update(p, 0, n_ - 1, 1); }

    Node query(const int l, const int r) const { return query(l, r, 0, n_ - 1, 1); }

    Node total() const { return S_[1]; }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int N;
    cin >> N;

    SegmentTree st(200000);

    long long ans = 1;

    for (int i = 0; i < N; i++) {
        int x;
        cin >> x;

        const auto [sumL, countL] = st.query(0, x);

        long long distFromLeftTrees = countL * (long long)x - sumL;

        const auto [sumTotal, countTotal] = st.total();

        const long long sumR = sumTotal - sumL;
        const long long countR = countTotal - countL;

        const long long distFromRightTrees = sumR - countR * (long long)x;

        const long long distFromTrees = (distFromLeftTrees + distFromRightTrees) % mod;

        if (i > 0)
            ans = (ans * distFromTrees) % mod;

        st.update(x);
    }

    cout << ans << '\n';

    return 0;
}
