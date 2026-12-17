#include <bits/stdc++.h>
using namespace std;

struct CNF {
    int vars = 0;
    vector<vector<int>> clauses;

    int newVar() { return ++vars; }

    void addClause(initializer_list<int> l) {
        clauses.push_back(vector<int>(l));
    }

    // z = a AND b
    void addAnd(int z, int a, int b) {
        addClause({-z, a});
        addClause({-z, b});
        addClause({-a, -b, z});
    }

    // z = a XOR b
    void addXor(int z, int a, int b) {
        addClause({-a, -b, -z});
        addClause({a, b, -z});
        addClause({a, -b, z});
        addClause({-a, b, z});
    }

    // z = a OR b
    void addOr(int z, int a, int b) {
        addClause({-a, z});
        addClause({-b, z});
        addClause({a, b, -z});
    }
};

struct Miter {
    CNF cnf;
    vector<int> x;      // x[0] = LSB, x[3] = MSB
    int out = 0;
    int const0 = 0;
};

Miter buildMiter(bool corrected) {
    Miter m;

    // x0..x3
    for (int i = 0; i < 4; ++i)
        m.x.push_back(m.cnf.newVar());

    // Константа 0
    m.const0 = m.cnf.newVar();
    m.cnf.addClause({-m.const0});

    // e = (x << 1) >> 1 = (x0, x1, x2, 0)
    int e[4];
    for (int i = 0; i < 3; ++i) e[i] = m.x[i];
    e[3] = m.const0;

    // f — второе выражение
    int f[4];
    if (!corrected) {
        // f = x
        for (int i = 0; i < 4; ++i) f[i] = m.x[i];
    } else {
        // f = x & ((1 << 3) - 1) = x & 0111
        for (int i = 0; i < 3; ++i) f[i] = m.x[i];
        f[3] = m.const0;
    }

    // d_i = e_i XOR f_i
    int d[4];
    for (int i = 0; i < 4; ++i) {
        d[i] = m.cnf.newVar();
        m.cnf.addXor(d[i], e[i], f[i]);
    }

    // OR-дерево
    int o1 = m.cnf.newVar();
    m.cnf.addOr(o1, d[0], d[1]);

    int o2 = m.cnf.newVar();
    m.cnf.addOr(o2, o1, d[2]);

    int o3 = m.cnf.newVar();
    m.cnf.addOr(o3, o2, d[3]);

    m.out = o3;

    // Требуем, чтобы митер был равен 1:
    // ищем вход, на котором выражения различаются.
    m.cnf.addClause({o3});

    return m;
}

// Простой DPLL с unit propagation
bool dpll(const vector<vector<int>>& clauses, vector<int>& assign, int nvars) {
    bool changed;
    do {
        changed = false;
        for (const auto& cl : clauses) {
            bool sat = false;
            int cntUn = 0;
            int lastLit = 0;

            for (int lit : cl) {
                int v = abs(lit);
                int val = assign[v];

                if (val == -1) {
                    ++cntUn;
                    lastLit = lit;
                } else if ((lit > 0 && val == 1) || (lit < 0 && val == 0)) {
                    sat = true;
                    break;
                }
            }

            if (sat) continue;

            if (cntUn == 0) return false;

            if (cntUn == 1) {
                int lit = lastLit;
                int v = abs(lit);
                int val = (lit > 0 ? 1 : 0);

                if (assign[v] != -1 && assign[v] != val)
                    return false;

                if (assign[v] == -1) {
                    assign[v] = val;
                    changed = true;
                }
            }
        }
    } while (changed);

    int var = -1;
    for (int i = 1; i <= nvars; ++i) {
        if (assign[i] == -1) {
            var = i;
            break;
        }
    }

    if (var == -1) return true;

    vector<int> save = assign;

    assign[var] = 1;
    if (dpll(clauses, assign, nvars)) return true;

    assign = save;
    assign[var] = 0;
    if (dpll(clauses, assign, nvars)) return true;

    assign = save;
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // 1) Митер для (x << 1) >> 1 и x
    Miter m1 = buildMiter(false);
    cout << "First miter: vars = " << m1.cnf.vars
         << ", clauses = " << m1.cnf.clauses.size() << '\n';

    vector<int> a1(m1.cnf.vars + 1, -1);
    bool sat1 = dpll(m1.cnf.clauses, a1, m1.cnf.vars);

    if (sat1) {
        cout << "SAT: counterexample exists\n";
        cout << "x3x2x1x0 = ";
        for (int i = 3; i >= 0; --i)
            cout << a1[m1.x[i]];
        cout << '\n';
    } else {
        cout << "UNSAT (unexpected)\n";
    }

    // 2) Митер для (x << 1) >> 1 и x & ((1 << 3) - 1)
    Miter m2 = buildMiter(true);
    cout << "Second miter: vars = " << m2.cnf.vars
         << ", clauses = " << m2.cnf.clauses.size() << '\n';

    vector<int> a2(m2.cnf.vars + 1, -1);
    bool sat2 = dpll(m2.cnf.clauses, a2, m2.cnf.vars);

    if (sat2) {
        cout << "SAT (unexpected)\n";
    } else {
        cout << "UNSAT: corrected optimization is equivalent\n";
    }

    return 0;
}
