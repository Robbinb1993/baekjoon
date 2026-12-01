#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, d;
    cin >> n;

    vector<pair<int, int>> intervals(n);
    vector<pair<int, int>> starts, ends;
    vector<bool> active(n, false);

    for (int i = 0; i < n; i++) {
        auto &[l, r] = intervals[i];
        cin >> l >> r;

        if (l > r)
            swap(l, r);

        starts.emplace_back(l, i);
        ends.emplace_back(r, i);
    }

    cin >> d;

    sort(starts.begin(), starts.end());
    sort(ends.begin(), ends.end());

    int lp = 0, rp = 0;
    int candidates = 0, ans = 0;

    for (auto [l, id] : starts) {
        int r = l + d;

        while (lp < n && starts[lp].first < l) {
            int idx = starts[lp++].second;

            if (active[idx]) {
                active[idx] = false;
                candidates--;
            }
        }

        while (rp < n && ends[rp].first <= r) {
            int idx = ends[rp++].second;

            if (intervals[idx].first >= l) {
                active[idx] = true;
                candidates++;
            }
        }

        ans = max(ans, candidates);
    }

    cout << ans << '\n';

    return 0;
}
