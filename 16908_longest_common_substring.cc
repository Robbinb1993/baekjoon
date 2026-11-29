#include <bits/stdc++.h>
using namespace std;

template <int ALPHABET = 27> class SuffixTree {
private:
    static constexpr int TERMINATOR = ALPHABET - 1;

    struct Node {
        int start;    // Start index of a representative suffix
        int depth;    // String length from root to this node
        int link = 0; // Suffix link

        uint64_t mask = 0;
        array<int, ALPHABET> to{};

        Node(const int s, const int d) : start(s), depth(d) {}
    };

    vector<int> text;
    vector<Node> tree;
    int activeNode = 0, pos = 0, n = 0;

    static vector<int> encode(const string &s) {
        vector<int> a;
        a.reserve(s.size() + 1);

        for (const char c : s)
            a.push_back(c - 'a');

        return a;
    }

    static int makeLeaf(const int suffix) { return -suffix - 1; }

    int representative(const int v) const { return v < 0 ? -v - 1 : tree[v].start; }

    void add(const int newChar) {
        ++n;   // Rule 1: Extend all existing leaves
        ++pos; // Include the new character

        int last = 0; // Last internal node awaiting a suffix link in this phase

        while (pos > 0) {
            // activeEdge = n - pos, activeLength = pos - 1
            int edgeChar = text[n - pos];
            int nextNode = tree[activeNode].to[edgeChar];

            // Skip/Count: Traverse complete edges
            while (nextNode > 0 && pos > tree[nextNode].depth - tree[activeNode].depth) {
                pos -= tree[nextNode].depth - tree[activeNode].depth;
                activeNode = nextNode;

                edgeChar = text[n - pos];
                nextNode = tree[activeNode].to[edgeChar];
            }

            if (nextNode == 0) {
                // Rule 2: Create a new leaf
                tree[activeNode].to[edgeChar] = makeLeaf(n - pos - tree[activeNode].depth);
                tree[activeNode].mask |= 1ULL << edgeChar;

                tree[last].link = activeNode;
                last = 0;
            } else {
                const int start = representative(nextNode);
                const int nextChar = text[start + tree[activeNode].depth + pos - 1];

                // Rule 3: Existing continuation, terminate the phase
                if (nextChar == newChar) {
                    tree[last].link = activeNode;
                    break;
                }

                // Rule 2: Split the existing edge
                const int splitDepth = tree[activeNode].depth + pos - 1;
                const int splitNode = (int)tree.size();

                tree.emplace_back(start, splitDepth);

                tree[splitNode].to[newChar] = makeLeaf(n - 1 - splitDepth);
                tree[splitNode].to[nextChar] = nextNode;
                tree[splitNode].mask = (1ULL << newChar) | (1ULL << nextChar);

                tree[activeNode].to[edgeChar] = splitNode;

                // Resolve the previous suffix link
                tree[last].link = splitNode;
                last = splitNode;
            }

            // Move to the next shorter suffix
            if (activeNode == 0)
                --pos; // Root rule
            else
                activeNode = tree[activeNode].link; // Follow suffix link
        }
    }

public:
    explicit SuffixTree(vector<int> a) : text(move(a)) {
        text.push_back(TERMINATOR);

        tree.reserve(text.size());
        tree.emplace_back(0, 0);

        for (const int c : text)
            add(c);
    }

    explicit SuffixTree(const string &s) : SuffixTree(encode(s)) {}

    static bool isLeaf(const int v) { return v < 0; }

    static int suffixStart(const int v) { return -v - 1; }

    int internalCount() const { return (int)tree.size(); }

    int size() const { return n - 1; }

    int depth(const int v) const { return isLeaf(v) ? n - suffixStart(v) : tree[v].depth; }

    int edgeStart(const int u, const int v) const { return representative(v) + depth(u); }

    int edgeLength(const int u, const int v) const { return depth(v) - depth(u); }

    int transition(const int u, const int c) const { return isLeaf(u) ? 0 : tree[u].to[c]; }

    int symbolAt(const int i) const { return text[i]; }

    const array<int, ALPHABET> &children(const int u) const { return tree[u].to; }

    uint64_t childMask(const int u) const { return isLeaf(u) ? 0 : tree[u].mask; }

    pair<int, int> getLongestCommonSubstring(const vector<int> &boundaries) const {
        const int N = boundaries.size();
        const int targetMask = (1 << N) - 1;

        struct Frame {
            int node;
            uint64_t remainingChildren;
            int stringMask = 0;
        };

        pair<int, int> best = {0, 0}; // Start, length

        stack<Frame> stk;
        stk.push({0, childMask(0)});

        while (!stk.empty()) {
            auto &frame = stk.top();

            if (frame.remainingChildren) {
                const int c = __builtin_ctzll(frame.remainingChildren);
                frame.remainingChildren &= frame.remainingChildren - 1;

                const int child = transition(frame.node, c);

                if (isLeaf(child)) {
                    const int start = suffixStart(child);

                    const auto it = lower_bound(boundaries.begin(), boundaries.end(), start);

                    if (*it != start) {
                        const int stringIdx = it - boundaries.begin();
                        frame.stringMask |= 1 << stringIdx;
                    }
                } else {
                    stk.push({child, childMask(child)});
                }
            } else {
                const int len = depth(frame.node);
                const int stringMask = frame.stringMask;

                if (stringMask == targetMask && len > best.second)
                    best = {representative(frame.node), len};

                stk.pop();

                if (!stk.empty())
                    stk.top().stringMask |= stringMask;
            }
        }

        return best;
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int N;
    cin >> N;

    vector<int> text;
    vector<string> strings(N);
    vector<int> separators;

    int totLen = 0;

    for (int i = 0; i < N; i++) {
        cin >> strings[i];
        totLen += int(strings[i].length());
        separators.push_back(totLen + i);
    }

    text.reserve(totLen + N);

    int separator = 26;

    for (const string &S : strings) {
        for (const char c : S) {
            text.push_back(c - 'a');
        }

        text.push_back(separator++);
    }

    text.pop_back();

    SuffixTree<36> st(move(text));

    cout << st.getLongestCommonSubstring(separators).second << '\n';

    return 0;
}
