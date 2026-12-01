#include <bits/stdc++.h>
using namespace std;

class EulerTour {
private:
    int n_;
    int timer_ = 0;

    vector<vector<int>> adj;
    vector<int> tin, tout;
    vector<int> parent, depth;

    void dfs(const int u, const int p, const int d) {
        tin[u] = timer_++;
        parent[u] = p;
        depth[u] = d;

        for (const int v : adj[u]) {
            if (v == p)
                continue;

            dfs(v, u, d + 1);
        }

        tout[u] = timer_++;
    }

public:
    explicit EulerTour(const int n)
        : n_(n), adj(n + 1), tin(n + 1, -1), tout(n + 1, -1), parent(n + 1, -1), depth(n + 1, 0) {}

    void addEdge(const int u, const int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    void build(const int root = 1) {
        timer_ = 0;

        fill(tin.begin(), tin.end(), -1);
        fill(tout.begin(), tout.end(), -1);
        fill(parent.begin(), parent.end(), -1);
        fill(depth.begin(), depth.end(), 0);

        dfs(root, 0, 0);
    }

    int getIn(const int u) const { return tin[u]; }

    int getOut(const int u) const { return tout[u]; }

    int getParent(const int u) const { return parent[u]; }

    int getDepth(const int u) const { return depth[u]; }

    pair<int, int> subtreeRange(const int u) const { return {tin[u], tout[u]}; }
};

class FenwickTree {
private:
    int n_;
    vector<long long> bit;

    void addInternal(int idx, const long long delta) {
        for (idx++; idx <= n_; idx += idx & -idx) {
            bit[idx] += delta;
        }
    }

    long long prefixSumInternal(int idx) const {
        long long sum = 0;

        for (idx++; idx > 0; idx -= idx & -idx) {
            sum += bit[idx];
        }

        return sum;
    }

public:
    explicit FenwickTree(const int n) : n_(n), bit(n + 1, 0) {}

    void add(const int idx, const long long delta) { addInternal(idx, delta); }

    long long prefixSum(const int idx) const { return prefixSumInternal(idx); }

    long long rangeSum(const int l, const int r) const {
        return prefixSumInternal(r) - prefixSumInternal(l - 1);
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int N, M;
    cin >> N >> M;

    EulerTour eu(N + 1);
    FenwickTree fw(2 * N + 1);

    for (int i = 1; i <= N; i++) {
        int p;
        cin >> p;
        if (p <= 0)
            continue;
        eu.addEdge(i, p);
    }

    eu.build();

    while (M--) {
        int q, i, w;

        cin >> q >> i;

        if (q == 1) {
            cin >> w;
            fw.add(eu.getIn(i), w);
        } else {
            cout << fw.rangeSum(eu.getIn(i), eu.getOut(i)) << '\n';
        }
    }

    return 0;
}
