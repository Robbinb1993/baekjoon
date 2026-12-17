#include <bits/stdc++.h>
using namespace std;

constexpr int IMPOSSIBLE = 1e9;
constexpr int LEN = 10;
constexpr int DX[5] = {0, -1, 0, 1, 0};
constexpr int DY[5] = {0, 0, 1, 0, -1};

void press(vector<string> &V, const int row, const int col) {
    for (int i = 0; i < 5; i++) {
        int nx = row + DX[i];
        int ny = col + DY[i];

        if (nx >= 0 && nx < LEN && ny >= 0 && ny < LEN)
            V[nx][ny] = (V[nx][ny] == '#') ? 'O' : '#';
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<string> grid(LEN);
    for (int i = 0; i < LEN; i++)
        cin >> grid[i];

    int best = IMPOSSIBLE;

    for (int p = 0; p < (1 << LEN); p++) {
        int currPresses = 0;
        vector<string> copy = grid;

        for (unsigned mask = p; mask; mask &= mask - 1) {
            int pos = countr_zero(mask);
            press(copy, 0, pos);
            currPresses++;
        }

        for (int i = 1; i < LEN; i++) {
            for (int j = 0; j < LEN; j++) {
                if (copy[i - 1][j] == 'O') {
                    press(copy, i, j);
                    currPresses++;
                }
            }
        }

        bool possible = true;
        for (int j = 0; j < LEN && possible; j++)
            if (copy[LEN - 1][j] == 'O')
                possible = false;

        if (possible)
            best = min(best, currPresses);
    }

    cout << ((best == IMPOSSIBLE) ? -1 : best) << '\n';

    return 0;
}
