#include <bits/stdc++.h>
using namespace std;

struct Student {
    int d;
    vector<int> algorithms;
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int N, K, D;
    cin >> N >> K >> D;

    vector<Student> students(N);

    for (auto &student : students) {
        int M;
        cin >> M >> student.d;

        student.algorithms.resize(M);

        for (int &a : student.algorithms)
            cin >> a;
    }

    sort(students.begin(), students.end(),
         [](const Student &a, const Student &b) { return a.d < b.d; });

    vector<int> counts(K + 1, 0);
    int ans = 0;
    int R = 0;

    for (int L = 0; L < N; L++) {
        while (R < N && students[R].d - students[L].d <= D) {
            for (const int a : students[R].algorithms)
                counts[a]++;

            R++;
        }

        const int S = R - L;

        int A = 0, B = 0;

        for (int a = 1; a <= K; a++) {
            if (counts[a] > 0)
                A++;

            if (counts[a] == S)
                B++;
        }

        ans = max(ans, (A - B) * S);

        for (const int a : students[L].algorithms)
            counts[a]--;
    }

    cout << ans << '\n';

    return 0;
}
