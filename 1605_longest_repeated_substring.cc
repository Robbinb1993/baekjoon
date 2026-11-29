#include <bits/stdc++.h>
using namespace std;

template <int ALPHABET = 27> class SuffixTree {
private:
    static constexpr int TERMINATOR = ALPHABET - 1;

    struct Node {
        int start, depth, link = 0;
        uint32_t mask = 0;
        array<int, ALPHABET> to{};

        Node(int s, int d) : start(s), depth(d) {}
    };

    vector<int> text;
    vector<Node> tree;
    int activeNode = 0, pos = 0, n = 0;

    static vector<int> encode(const string &s) {
        vector<int> a;
        a.reserve(s.size() + 1);

        for (char c : s)
            a.push_back(c - 'a');

        return a;
    }

    static int makeLeaf(int suffix) { return -suffix - 1; }

    int representative(int v) const { return v < 0 ? -v - 1 : tree[v].start; }

    void add(int x) {
        ++n;
        ++pos;

        int last = 0;

        while (pos > 0) {
            int edge = text[n - pos];
            int v = tree[activeNode].to[edge];

            // Skip complete edges
            while (v > 0 && pos > tree[v].depth - tree[activeNode].depth) {
                pos -= tree[v].depth - tree[activeNode].depth;
                activeNode = v;

                edge = text[n - pos];
                v = tree[activeNode].to[edge];
            }

            if (v == 0) {
                // Create a new leaf
                tree[activeNode].to[edge] = makeLeaf(n - pos - tree[activeNode].depth);

                tree[activeNode].mask |= 1u << edge;

                tree[last].link = activeNode;
                last = 0;
            } else {
                const int start = representative(v);
                const int t = text[start + tree[activeNode].depth + pos - 1];

                // The suffix already exists
                if (t == x) {
                    tree[last].link = activeNode;
                    break;
                }

                // Split the existing edge
                const int d = tree[activeNode].depth + pos - 1;
                const int u = (int)tree.size();

                tree.emplace_back(start, d);

                tree[u].to[x] = makeLeaf(n - 1 - d);
                tree[u].to[t] = v;
                tree[u].mask = (1u << x) | (1u << t);

                tree[activeNode].to[edge] = u;

                tree[last].link = u;
                last = u;
            }

            if (activeNode == 0)
                --pos;
            else
                activeNode = tree[activeNode].link;
        }
    }

public:
    explicit SuffixTree(vector<int> a) : text(move(a)) {
        text.push_back(TERMINATOR);

        tree.reserve(text.size());
        tree.emplace_back(0, 0);

        for (int c : text)
            add(c);
    }

    explicit SuffixTree(const string &s) : SuffixTree(encode(s)) {}

    static bool isLeaf(int v) { return v < 0; }

    static int suffixStart(int v) { return -v - 1; }

    int internalCount() const { return (int)tree.size(); }

    int size() const { return n - 1; }

    int depth(int v) const { return isLeaf(v) ? n - suffixStart(v) : tree[v].depth; }

    int edgeStart(int u, int v) const { return representative(v) + depth(u); }

    int edgeLength(int u, int v) const { return depth(v) - depth(u); }

    int transition(int u, int c) const { return isLeaf(u) ? 0 : tree[u].to[c]; }

    int symbolAt(int i) const { return text[i]; }

    const array<int, ALPHABET> &children(int u) const { return tree[u].to; }

    uint32_t childMask(int u) const { return isLeaf(u) ? 0 : tree[u].mask; }

    int longestRepeatedSubstringLength() const {
        int longest = 0;
        vector<int> pending{0};
        while (!pending.empty()) {
            const int u = pending.back();
            pending.pop_back();

            // Every non-root internal node has at least two leaves below it.
            longest = max(longest, depth(u));
            for (uint32_t mask = childMask(u); mask; mask &= mask - 1) {
                const int child = transition(u, __builtin_ctz(mask));
                if (child > 0)
                    pending.push_back(child);
            }
        }
        return longest;
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int length;
    string s;
    cin >> length >> s;

    SuffixTree<> tree(s);
    cout << tree.longestRepeatedSubstringLength() << '\n';
    return 0;
}
