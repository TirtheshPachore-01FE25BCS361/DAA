#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

// Builds the Bad-Character last-occurrence table over extended ASCII (256 chars).
vector<int> buildBadCharTable(const string& pat) {
    vector<int> last(256, -1);
    for (int i = 0; i < (int)pat.size(); ++i) {
        last[static_cast<unsigned char>(pat[i])] = i;
    }
    return last;
}

// Builds the Good-Suffix shift table in Theta(m) time.
vector<int> buildGoodSuffixTable(const string& pat) {
    int m = (int)pat.size();
    vector<int> shift(m + 1, 0);
    vector<int> borderPos(m + 1, 0);

    int i = m;
    int j = m + 1;
    borderPos[i] = j;

    // Case 1: Matching suffix occurs elsewhere in pat.
    while (i > 0) {
        while (j <= m && pat[i - 1] != pat[j - 1]) {
            if (shift[j] == 0) {
                shift[j] = j - i;
            }
            j = borderPos[j];
        }
        --i;
        --j;
        borderPos[i] = j;
    }

    // Case 2: Only a prefix of pat matches a suffix of the matched portion.
    j = borderPos[0];
    for (int k = 0; k <= m; ++k) {
        if (shift[k] == 0) {
            shift[k] = j;
        }
        if (k == j) {
            j = borderPos[j];
        }
    }
    return shift;
}

// Full Boyer-Moore string search combining Bad-Character and Good-Suffix heuristics.
vector<int> boyerMooreSearch(const string& text, const string& pat, long long* comparisons = nullptr) {
    vector<int> matches;
    int n = (int)text.size();
    int m = (int)pat.size();
    if (comparisons) *comparisons = 0;

    if (m == 0) {
        matches.push_back(0); // Standard convention: empty pattern matches at index 0.
        return matches;
    }
    if (m > n) return matches;

    vector<int> last = buildBadCharTable(pat);
    vector<int> goodSuffix = buildGoodSuffixTable(pat);

    int s = 0; // Alignment offset of pattern in text
    while (s <= n - m) {
        int j = m - 1;
        while (j >= 0 && pat[j] == text[s + j]) {
            if (comparisons) (*comparisons)++;
            --j;
        }

        if (j < 0) {
            matches.push_back(s);
            s += goodSuffix[0]; // Shift safely without missing overlapping matches.
        } else {
            if (comparisons) (*comparisons)++;
            int badCharShift = j - last[static_cast<unsigned char>(text[s + j])];
            int gsShift = goodSuffix[j + 1];
            s += max({1, badCharShift, gsShift});
        }
    }
    return matches;
}

int main() {
    string text, pat;
    cout << "Enter text: ";
    getline(cin, text);
    cout << "Enter pattern: ";
    getline(cin, pat);

    long long comps = 0;
    vector<int> hits = boyerMooreSearch(text, pat, &comps);

    if (hits.empty()) {
        cout << "No match found (" << comps << " comparisons).\n";
    } else {
        cout << "Matches at indices:";
        for (int idx : hits) cout << " " << idx;
        cout << " (" << comps << " comparisons).\n";
    }
    return 0;
}
