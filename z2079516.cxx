// z2079516.cxx  (rename 2079516 to your Z-ID)
// Build: g++ -std=c++17 -O2 -Wall -Wextra -pedantic -o z2079516 z2079516.cxx
// Run:   ./z2079516 input.txt

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <algorithm>
#include <cctype>

using namespace std;

static inline bool strip_punct(char c) {
    // EXACT list from spec: , . ; ( ) "
    const string P = ",.;()\"";
    return P.find(c) != string::npos;
}

static string clean(const string& t) {
    string out;
    out.reserve(t.size());
    for (unsigned char ch : t) {
        if (!strip_punct(ch)) out.push_back((char)tolower(ch));
    }
    return out;
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        cerr << "usage: " << (argc ? argv[0] : "prog") << " <input-file>\n";
        return 1;
    }
    string filename = argv[1];
    ifstream in(filename);
    if (!in) { cerr << "cannot open file: " << filename << "\n"; return 1; }

    long long total = 0;
    unordered_map<int,int> lenCount;          // length -> occurrences
    int longest = 0;
    unordered_set<string> longestSet;         // unique longest words

    string line;
    while (getline(in, line)) {
        if (!line.empty() && line[0] == '#') continue;   // ignore comment lines
        string tok;
        stringstream ss(line);
        while (ss >> tok) {
            string w = clean(tok);
            if (w.empty()) continue;
            int L = (int)w.size();
            ++total;
            ++lenCount[L];
            if (L > longest) { longest = L; longestSet.clear(); longestSet.insert(w); }
            else if (L == longest) longestSet.insert(w);
        }
    }

    // length with maximum count (tie -> smaller length)
    int bestLen = 0, bestCnt = 0;
    for (auto &kv : lenCount) {
        int L = kv.first, C = kv.second;
        if (C > bestCnt || (C == bestCnt && (bestLen == 0 || L < bestLen))) {
            bestLen = L; bestCnt = C;
        }
    }

    // ---- EXACT TEXT LINES (match sample) ----
    cout << filename << " contains " << total << " words\n";
    if (bestCnt > 0)
        cout << "words of size " << bestLen << " occur the most: " << bestCnt << " times\n";
    cout << "the longest words have " << longest << " letters and occur "
         << (lenCount.count(longest) ? lenCount[longest] : 0) << " times\n";

    // list unique longest words, alphabetically (no duplicates)
    vector<string> list(longestSet.begin(), longestSet.end());
    sort(list.begin(), list.end());
    for (const string& w : list) cout << w << "\n";

    return 0;
}
