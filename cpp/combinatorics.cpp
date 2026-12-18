#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

// 1. Generate all permutations of distinct items in lexicographical order.
void genPermutations(const vector<string>& items, vector<bool>& used,
                     vector<string>& current, vector<vector<string>>& out) {
    if (current.size() == items.size()) {
        out.push_back(current);
        return;
    }
    for (size_t i = 0; i < items.size(); ++i) {
        if (used[i]) continue;
        used[i] = true;
        current.push_back(items[i]);
        genPermutations(items, used, current, out);
        current.pop_back();
        used[i] = false;
    }
}

// 2. Generate all k-combinations C(n, k) by advancing start index.
void genCombinations(const vector<string>& items, size_t start, size_t k,
                     vector<string>& current, vector<vector<string>>& out) {
    if (current.size() == k) {
        out.push_back(current);
        return;
    }
    // Prune branches that cannot possibly reach size k with remaining items.
    size_t needed = k - current.size();
    for (size_t i = start; i + needed <= items.size(); ++i) {
        current.push_back(items[i]);
        genCombinations(items, i + 1, k, current, out);
        current.pop_back();
    }
}

// 3. Generate all 2^n subsets (power set) via include/exclude recursion.
void genSubsets(const vector<string>& items, size_t idx,
                vector<string>& current, vector<vector<string>>& out) {
    if (idx == items.size()) {
        out.push_back(current);
        return;
    }
    // Branch 1: include items[idx]
    current.push_back(items[idx]);
    genSubsets(items, idx + 1, current, out);
    current.pop_back();

    // Branch 2: exclude items[idx]
    genSubsets(items, idx + 1, current, out);
}

void printCollection(const string& title, const vector<vector<string>>& groups) {
    cout << title << " (count = " << groups.size() << "):\n";
    for (const auto& g : groups) {
        cout << "  {";
        for (size_t i = 0; i < g.size(); ++i) {
            cout << g[i] << (i + 1 == g.size() ? "" : ", ");
        }
        cout << "}\n";
    }
}

int main() {
    int n, k;
    cout << "Enter n and k: ";
    if (!(cin >> n >> k) || n < 0 || k < 0) return 0;

    vector<string> items(n);
    if (n > 0) {
        cout << "Enter " << n << " distinct elements: ";
        for (int i = 0; i < n; ++i) cin >> items[i];
    }

    sort(items.begin(), items.end());
    // Deduplicate to guarantee uniqueness if input has repeats.
    items.erase(unique(items.begin(), items.end()), items.end());

    vector<bool> used(items.size(), false);
    vector<string> current;
    vector<vector<string>> perms, combs, subsets;

    genPermutations(items, used, current, perms);
    if ((size_t)k <= items.size()) {
        genCombinations(items, 0, (size_t)k, current, combs);
    }
    genSubsets(items, 0, current, subsets);

    printCollection("Permutations", perms);
    printCollection("Combinations (k=" + to_string(k) + ")", combs);
    printCollection("Subsets (Power Set)", subsets);
    return 0;
}
