#include <bits/stdc++.h>
using namespace std;

int n = 4, m = 4, V = 16;
vector<vector<int>> clauses;

int id(int i, int j) {
  return (i - 1) * m + j;
}

void genComb(const vector<int>& v, int pos, int need,
             vector<int>& cur, vector<vector<int>>& out) {
  if (need == 0) {
    out.push_back(cur);
    return;
  }
  for (int i = pos; i + (need - 1) < (int)v.size(); ++i) {
    cur.push_back(v[i]);
    genComb(v, i + 1, need - 1, cur, out);
    cur.pop_back();
  }
}

// Ровно k истинных переменных среди vars
void addExactly(const vector<int>& vars, int k) {
  int N = (int)vars.size();
  if (k < 0 || k > N) {
    clauses.push_back({});
    return;
  }

  // Не менее k: для каждого подмножества размера N-k+1
  // хотя бы одна переменная истинна
  if (k > 0) {
    int need = N - k + 1;
    vector<int> cur;
    vector<vector<int>> subs;
    genComb(vars, 0, need, cur, subs);
    for (auto& s : subs) {
      vector<int> c;
      for (int x : s) c.push_back(x);
      clauses.push_back(c);
    }
  }

  // Не более k: для каждого подмножества размера k+1
  // хотя бы одна переменная ложна
  if (k < N) {
    int need = k + 1;
    vector<int> cur;
    vector<vector<int>> subs;
    genComb(vars, 0, need, cur, subs);
    for (auto& s : subs) {
      vector<int> c;
      for (int x : s) c.push_back(-x);
      clauses.push_back(c);
    }
  }
}

bool propagate(const vector<vector<int>>& cls, vector<int>& asg) {
  bool changed = true;
  while (changed) {
    changed = false;
    for (auto& c : cls) {
      bool sat = false;
      int un = 0, last = 0;
      for (int lit : c) {
        int v = abs(lit);
        if (asg[v] == -1) {
          un++;
          last = lit;
        } else if ((lit > 0 && asg[v] == 1) ||
                   (lit < 0 && asg[v] == 0)) {
          sat = true;
          break;
        }
      }
      if (sat) continue;
      if (un == 0) return false;
      if (un == 1) {
        int v = abs(last);
        int val = (last > 0 ? 1 : 0);
        if (asg[v] == -1) {
          asg[v] = val;
          changed = true;
        } else if (asg[v] != val) {
          return false;
        }
      }
    }
  }
  return true;
}

bool dpll(const vector<vector<int>>& cls, vector<int>& asg) {
  if (!propagate(cls, asg)) return false;

  bool allSat = true;
  int var = -1;

  for (auto& c : cls) {
    bool sat = false;
    for (int lit : c) {
      int v = abs(lit);
      if (asg[v] != -1 &&
          ((lit > 0 && asg[v] == 1) ||
           (lit < 0 && asg[v] == 0))) {
        sat = true;
        break;
      }
    }
    if (!sat) {
      allSat = false;
      for (int lit : c) {
        int v = abs(lit);
        if (asg[v] == -1) {
          var = v;
          break;
        }
      }
      if (var != -1) break;
    }
  }

  if (allSat) return true;
  if (var == -1) return false;

  for (int val : {1, 0}) {
    vector<int> b = asg;
    b[var] = val;
    if (dpll(cls, b)) {
      asg = b;
      return true;
    }
  }
  return false;
}

int main() {
  // -1 — скрытая клетка, число — открытая клетка с подсказкой
  int clue[4][4] = {
      {-1, -1, -1, -1},
      {-1, 3, 1, 1},
      {-1, 1, 0, 0},
      {-1, 1, 0, 0}
  };

  for (int i = 1; i <= 4; ++i) {
    for (int j = 1; j <= 4; ++j) {
      if (clue[i - 1][j - 1] == -1) continue;

      // Открытая клетка не содержит мину
      clauses.push_back({-id(i, j)});

      vector<int> neigh;
      for (int di = -1; di <= 1; ++di) {
        for (int dj = -1; dj <= 1; ++dj) {
          if (di == 0 && dj == 0) continue;
          int ni = i + di, nj = j + dj;
          if (ni >= 1 && ni <= 4 && nj >= 1 && nj <= 4) {
            neigh.push_back(id(ni, nj));
          }
        }
      }
      addExactly(neigh, clue[i - 1][j - 1]);
    }
  }

  ofstream f("field.cnf");
  f << "p cnf " << V << " " << clauses.size() << "\n";
  for (auto& c : clauses) {
    for (int lit : c) f << lit << " ";
    f << "0\n";
  }
  f.close();

  vector<int> asg(V + 1, -1);
  bool ok = dpll(clauses, asg);

  if (!ok) {
    cout << "UNSAT\n";
    return 0;
  }

  for (int v = 1; v <= V; ++v)
    if (asg[v] == -1) asg[v] = 0;

  cout << "SAT\n";
  cout << "Mines:";
  for (int i = 1; i <= 4; ++i)
    for (int j = 1; j <= 4; ++j)
      if (asg[id(i, j)] == 1)
        cout << " (" << i << "," << j << ")";
  cout << "\nGrid:\n";

  for (int i = 1; i <= 4; ++i) {
    for (int j = 1; j <= 4; ++j) {
      if (clue[i - 1][j - 1] != -1)
        cout << clue[i - 1][j - 1] << " ";
      else
        cout << (asg[id(i, j)] ? "M" : ".") << " ";
    }
    cout << "\n";
  }
  return 0;
}
