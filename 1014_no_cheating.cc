#include <bits/stdc++.h>
using namespace std;

const int dx[] = {-1, 0, 1, -1, 0, 1};
const int dy[] = {-1, -1, -1, 1, 1, 1};

class HopcroftKarp {
private:
    int nLeft_, nRight_;
    int flow_ = 0, shortest_;

    vector<vector<int>> g_;
    vector<int> leftMatch_, rightMatch_, dist_;

    bool bfs() {
        queue<int> q;

        fill(dist_.begin(), dist_.end(), -1);
        shortest_ = INT_MAX;

        for (int u = 0; u < nLeft_; ++u) {
            if (leftMatch_[u] == -1) {
                dist_[u] = 0;
                q.push(u);
            }
        }

        while (!q.empty()) {
            const int u = q.front();
            q.pop();

            if (dist_[u] >= shortest_)
                continue;

            for (const int v : g_[u]) {
                const int next = rightMatch_[v];

                if (next == -1) {
                    shortest_ = dist_[u] + 1;
                } else if (dist_[next] == -1) {
                    dist_[next] = dist_[u] + 1;
                    q.push(next);
                }
            }
        }

        return shortest_ != INT_MAX;
    }

    bool dfs(const int u) {
        for (const int v : g_[u]) {
            const int next = rightMatch_[v];

            if (next == -1 ? dist_[u] + 1 == shortest_
                           : dist_[u] + 1 < shortest_ && dist_[next] == dist_[u] + 1 && dfs(next)) {

                leftMatch_[u] = v;
                rightMatch_[v] = u;
                return true;
            }
        }

        dist_[u] = -1;
        return false;
    }

public:
    HopcroftKarp(const int nLeft, const int nRight)
        : nLeft_(nLeft), nRight_(nRight), g_(nLeft), leftMatch_(nLeft, -1), rightMatch_(nRight, -1),
          dist_(nLeft) {}

    void addEdge(const int u, const int v) { g_[u].push_back(v); }

    int getMaxMatching() {
        while (bfs()) {
            for (int u = 0; u < nLeft_; ++u) {
                if (leftMatch_[u] == -1 && dfs(u))
                    ++flow_;
            }
        }

        return flow_;
    }

    pair<vector<int>, vector<int>> minimumVertexCover() const {
        vector<int> L, R;

        for (int u = 0; u < nLeft_; ++u) {
            if (dist_[u] == -1)
                L.push_back(u);
            else if (leftMatch_[u] != -1)
                R.push_back(leftMatch_[u]);
        }

        return {L, R};
    }

    vector<pair<int, int>> getEdges() const {
        vector<pair<int, int>> ans;

        for (int u = 0; u < nLeft_; ++u) {
            if (leftMatch_[u] != -1)
                ans.emplace_back(u, leftMatch_[u]);
        }

        return ans;
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int C;
    cin >> C;

    while (C--) {
        int N, M;
        cin >> N >> M;

        vector<string> grid(N);

        for (int x = 0; x < N; x++)
            cin >> grid[x];

        vector<vector<int>> id(N, vector<int>(M, -1));

        int nLeft = 0, nRight = 0;

        for (int x = 0; x < N; x++) {
            for (int y = 0; y < M; y++) {
                if (grid[x][y] == 'x')
                    continue;

                if (y % 2 == 0)
                    id[x][y] = nLeft++;
                else
                    id[x][y] = nRight++;
            }
        }

        HopcroftKarp hk(nLeft, nRight);

        // Add conflict edges
        for (int x = 0; x < N; x++) {
            for (int y = 0; y < M; y += 2) {
                if (id[x][y] == -1)
                    continue;

                for (int d = 0; d < 6; d++) {
                    const int nx = x + dx[d];
                    const int ny = y + dy[d];

                    if (nx < 0 || nx >= N || ny < 0 || ny >= M)
                        continue;

                    if (id[nx][ny] == -1)
                        continue;

                    hk.addEdge(id[x][y], id[nx][ny]);
                }
            }
        }

        const int freeCells = nLeft + nRight;
        const int maxMatching = hk.getMaxMatching();

        cout << freeCells - maxMatching << '\n';
    }

    return 0;
}
