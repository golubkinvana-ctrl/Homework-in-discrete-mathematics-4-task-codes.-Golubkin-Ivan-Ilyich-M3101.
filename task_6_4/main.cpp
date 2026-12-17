#include <bits/stdc++.h>
using namespace std;

vector<int> parseInts(const string& line) {
    stringstream ss(line);
    vector<int> v;
    int x;
    while (ss >> x) v.push_back(x);
    return v;
}

vector<int> readClause() {
    string line;
    while (getline(cin, line)) {
        if (line.find_first_not_of(" \t\r\n") == string::npos) continue;
        auto a = parseInts(line);
        vector<int> c;
        for (int x : a) {
            if (x == 0) break;
            c.push_back(x);
        }
        return c;
    }
    return {};
}

bool isResolvent(const vector<int>& P, const vector<int>& Q, const vector<int>& R) {
    set<int> p(P.begin(), P.end());
    set<int> q(Q.begin(), Q.end());
    set<int> r(R.begin(), R.end());

    for (int lit : p) {
        int opp = -lit;
        if (q.count(opp)) {
            set<int> res;
            for (int x : p) if (x != lit) res.insert(x);
            for (int x : q) if (x != opp) res.insert(x);
            if (res == r) return true;
        }
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int m;
    if (!(cin >> m)) return 0;
    string line;
    getline(cin, line);

    vector<vector<int>> clauses;
    for (int i = 0; i < m; ++i) {
        clauses.push_back(readClause());
    }

    int s;
    cin >> s;
    getline(cin, line);

    bool allOk = true;

    for (int step = 1; step <= s; ++step) {
        getline(cin, line);
        while (line.find_first_not_of(" \t\r\n") == string::npos) {
            getline(cin, line);
        }
        auto a = parseInts(line);

        vector<int> R;
        bool formatOk = (a.size() >= 3);
        bool zeroFound = false;

        if (formatOk) {
            for (size_t i = 2; i < a.size(); ++i) {
                if (a[i] == 0) {
                    zeroFound = true;
                    break;
                }
                R.push_back(a[i]);
            }
            if (!zeroFound) formatOk = false;
        }

        bool ok = false;
        string reason;

        if (!formatOk) {
            reason = "bad step format";
        } else {
            int p1 = a[0], p2 = a[1];
            if (p1 < 1 || p1 > (int)clauses.size() ||
                p2 < 1 || p2 > (int)clauses.size()) {
                reason = "bad parent index";
            } else {
                ok = isResolvent(clauses[p1 - 1], clauses[p2 - 1], R);
                reason = ok ? "valid resolvent" : "not a resolvent of parents";
            }
        }

        cout << "Step " << step << ": "
             << (ok ? "OK" : "ERROR") << " (" << reason << ")\n";

        if (!ok) allOk = false;
        clauses.push_back(R);
    }

    bool lastEmpty = (!clauses.empty() && clauses.back().empty());
    if (allOk && lastEmpty) {
        cout << "Refutation accepted\n";
    } else {
        cout << "Refutation rejected\n";
    }
    return 0;
}
