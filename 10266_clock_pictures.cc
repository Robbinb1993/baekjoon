#include <bits/stdc++.h>
using namespace std;

const int FULL_CIRCLE = 360000;

vector<int> getDeltas(vector<int> &angles) {
    sort(angles.begin(), angles.end());

    int n = int(angles.size());
    vector<int> deltas(n);

    for (int i = 0; i < n; i++)
        deltas[i] = (angles[(i + 1) % n] - angles[i] + FULL_CIRCLE) % FULL_CIRCLE;

    return deltas;
}

class KMP {
private:
    const vector<int> S;
    const int n;
    vector<int> b;

    void preprocess(const vector<int> &P);

public:
    KMP(const vector<int> &S) : S(S), n((int)S.size()) {}

    bool contains(const vector<int> &P);
};

void KMP::preprocess(const vector<int> &P) {
    b.assign(int(P.size()) + 1, 0);

    int i = 0, j = -1;
    b[0] = -1;

    while (i < int(P.size())) {
        while (j >= 0 && P[i] != P[j])
            j = b[j];

        i++;
        j++;
        b[i] = j;
    }
}

bool KMP::contains(const vector<int> &P) {
    if (P.empty())
        return true;

    preprocess(P);

    int i = 0, j = 0;

    while (i < n) {
        while (j >= 0 && S[i] != P[j])
            j = b[j];

        i++;
        j++;

        if (j == int(P.size()))
            return true;
    }

    return false;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int N;
    cin >> N;

    vector<int> C1(N), C2(N);

    for (int &x : C1)
        cin >> x;

    for (int &x : C2)
        cin >> x;

    vector<int> D1 = getDeltas(C1);
    vector<int> D2 = getDeltas(C2);

    vector<int> doubled = D1;
    doubled.insert(doubled.end(), D1.begin(), D1.end());

    KMP kmp(doubled);
    if (kmp.contains(D2)) {
        cout << "possible\n";
    } else {
        cout << "impossible\n";
    }

    return 0;
}
