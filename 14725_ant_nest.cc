#include <bits/stdc++.h>
using namespace std;

class Trie {
private:
    void print(const int level) const {
        for (const auto &[word, child] : children) {
            for (int i = 0; i < level; i++)
                cout << "--";

            cout << word << '\n';
            child->print(level + 1);
        }
    }

public:
    map<string, Trie *> children;

    ~Trie() {
        for (auto &[word, child] : children)
            delete child;
    }

    void insert(const vector<string> &words) {
        Trie *node = this;

        for (const string &word : words) {
            if (node->children[word] == nullptr)
                node->children[word] = new Trie();

            node = node->children[word];
        }
    }

    void print() { print(0); }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    Trie dictionary;
    while (N--) {
        int K;
        cin >> K;

        vector<string> words(K);
        for (auto &word : words)
            cin >> word;

        dictionary.insert(words);
    }

    dictionary.print();

    return 0;
}
