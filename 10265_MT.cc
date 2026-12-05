#include <bits/stdc++.h>
using namespace std;

vector<int> outbound;
vector<vector<int>> inbound;
vector<int> seen;

vector<pair<int, int>> components;

pair<int, int> DFS(const int u, const int p, const int depth) {
    if (seen[u] != -1) {
        return {depth - seen[u], 0};
    }

    seen[u] = depth;

    int nodes = 1;
    int cycle = 0;

    if (outbound[u] != p) {
        auto [c, n] = DFS(outbound[u], u, depth + 1);
        cycle = c;
        nodes += n;
    } else if (p != -1 && outbound[p] == u) {
        cycle = 2;
    }

    for (const int v : inbound[u]) {
        if (seen[v] == -1) {
            auto [c, n] = DFS(v, u, depth + 1);
            cycle = max(cycle, c);
            nodes += n;
        }
    }

    return {cycle, nodes};
}

vector<vector<int>> DP;

int solve(const int idx, const int rem) {
    if (idx == int(components.size()) || rem == 0) {
        return 0;
    }

    if (DP[idx][rem] != -1) {
        return DP[idx][rem];
    }

    int ans = solve(idx + 1, rem);

    auto [cycle, nodes] = components[idx];

    int nodesWithoutCycle = nodes - cycle;
    for (int take = 0; take <= nodesWithoutCycle && take + cycle <= rem; take++) {
        ans = max(ans, take + cycle + solve(idx + 1, rem - take - cycle));
    }

    return DP[idx][rem] = ans;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int N, K;
    cin >> N >> K;

    outbound.resize(N);
    inbound.resize(N);
    seen.assign(N, -1);

    for (int i = 0; i < N; i++) {
        int x;
        cin >> x;
        x--;

        outbound[i] = x;
        inbound[x].push_back(i);
    }

    for (int i = 0; i < N; i++) {
        if (seen[i] == -1) {
            components.push_back(DFS(i, -1, 0));
        }
    }

    DP.assign(components.size(), vector<int>(K + 1, -1));

    cout << solve(0, K) << '\n';

    return 0;
}
