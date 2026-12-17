#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int from, to, weight;
};

class Dijkstra {
private:
    static constexpr long long INF = LLONG_MAX;

    vector<vector<pair<int, int>>> adj;
    vector<long long> dist;

public:
    Dijkstra(int n) : adj(n), dist(n, INF) {}

    void addEdge(int u, int v, int w) { adj[u].emplace_back(v, w); }

    void compute(int src) {
        fill(dist.begin(), dist.end(), INF);

        priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> pq;

        dist[src] = 0;
        pq.emplace(0, src);

        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();

            if (d > dist[u])
                continue;

            for (auto [v, w] : adj[u]) {
                long long nextD = d + w;

                if (nextD < dist[v]) {
                    dist[v] = nextD;
                    pq.emplace(nextD, v);
                }
            }
        }
    }

    long long getDistance(int v) const { return dist[v]; }

    const vector<long long> &getDistances() const { return dist; }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;

    vector<Edge> edges(M);
    Dijkstra dijkstra(N + 1);

    for (int i = 0; i < M; i++) {
        cin >> edges[i].from >> edges[i].to >> edges[i].weight;
        auto [f, t, w] = edges[i];
        dijkstra.addEdge(f, t, w);
        dijkstra.addEdge(t, f, w);
    }

    double best = 1e9;

    for (int i = 1; i <= N; i++) {
        dijkstra.compute(i);
        const auto &distances = dijkstra.getDistances();

        double curr = 0;

        for (auto e : edges) {
            int mxTime = max(distances[e.to], distances[e.from]);
            int mnTime = min(distances[e.to], distances[e.from]);
            int diff = mxTime - mnTime;
            int remDist = e.weight - diff;
            double time = mxTime + remDist / 2.0;
            curr = max(curr, time);
        }

        best = min(best, curr);
    }

    cout << fixed << setprecision(1) << best << '\n';

    return 0;
}
