#include <bits/stdc++.h>
using namespace std;

static constexpr long long MOD = 1e9 + 7;

class SegmentTree {
private:
    struct Lazy {
        long long a = 1;
        long long b = 0;
    };

    struct Node {
        long long sum = 0;
        Lazy lazy;
    };

    int n_;
    vector<Node> S_;

    void build(const vector<long long> &A, const int L, const int R, const int idx) {
        if (L == R) {
            S_[idx].sum = A[L] % MOD;
            return;
        }

        const int M = (L + R) / 2;

        build(A, L, M, 2 * idx);
        build(A, M + 1, R, 2 * idx + 1);

        S_[idx].sum = (S_[2 * idx].sum + S_[2 * idx + 1].sum) % MOD;
    }

    void apply(const int idx, const int len, const long long a, const long long b) {
        auto &node = S_[idx];

        node.lazy.a = node.lazy.a * a % MOD;
        node.lazy.b = (node.lazy.b * a + b) % MOD;
        node.sum = (node.sum * a + len * b) % MOD;
    }

    void push(const int L, const int R, const int idx) {
        const auto [a, b] = S_[idx].lazy;

        if (L == R || (a == 1 && b == 0))
            return;

        const int M = (L + R) / 2;
        const int left = 2 * idx;
        const int right = 2 * idx + 1;

        apply(left, M - L + 1, a, b);
        apply(right, R - M, a, b);

        // Reset parent lazy state
        S_[idx].lazy = {1, 0};
    }

    long long query(const int l, const int r, const int L, const int R, const int idx) {
        if (l <= L && R <= r)
            return S_[idx].sum;

        push(L, R, idx);

        const int M = (L + R) / 2;
        long long sum = 0;

        if (l <= M)
            sum += query(l, r, L, M, 2 * idx);

        if (r > M)
            sum += query(l, r, M + 1, R, 2 * idx + 1);

        return sum % MOD;
    }

    void update(const int l, const int r, const long long a, const long long b, const int L,
                const int R, const int idx) {
        if (l <= L && R <= r) {
            apply(idx, R - L + 1, a, b);
            return;
        }

        push(L, R, idx);

        const int M = (L + R) / 2;

        if (l <= M)
            update(l, r, a, b, L, M, 2 * idx);

        if (r > M)
            update(l, r, a, b, M + 1, R, 2 * idx + 1);

        S_[idx].sum = (S_[2 * idx].sum + S_[2 * idx + 1].sum) % MOD;
    }

public:
    explicit SegmentTree(const vector<long long> &A) : n_((int)A.size()), S_(4 * n_) {
        if (n_ > 0)
            build(A, 0, n_ - 1, 1);
    }

    long long query(const int l, const int r) { return query(l, r, 0, n_ - 1, 1); }

    void update(const int l, const int r, const long long a, const long long b) {
        update(l, r, a, b, 0, n_ - 1, 1);
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    vector<long long> A(N);

    for (auto &v : A)
        cin >> v;

    SegmentTree tree(A);

    int M;
    cin >> M;

    while (M--) {
        int type, l, r;
        cin >> type >> l >> r;

        --l;
        --r;

        if (type == 4) {
            cout << tree.query(l, r) << '\n';
        } else {
            long long v;
            cin >> v;

            if (type == 1)
                tree.update(l, r, 1, v);
            else if (type == 2)
                tree.update(l, r, v, 0);
            else if (type == 3)
                tree.update(l, r, 0, v);
        }
    }

    return 0;
}
