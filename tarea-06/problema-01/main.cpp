#include <iostream>
#include <vector>
#include <string>
#include <utility>
#include <algorithm>
#include <cmath>
#include <climits>
using namespace std;

/*
 * Autor: Luis Isea | Carnet: 19-10175
 * Tarea 6 - QTREE (SPOJ)
 *
 * BFS para guardar padre, profundidad y arista.
 * Bloques de ~sqrt(n): marcar nodos de abajo hacia arriba.
 * QUERY: saltar bloques completos, recorrer el ultimo tramo.
 * CHANGE: actualizar el costo y los máximos del bloque afectado.
 */

struct Tree {
    int n, lim;
    vector<vector<pair<int, int>>> gra;
    vector<vector<int>> kids;
    vector<int> par, dep, edg, cost, child, q, head, mx;
    vector<bool> mark;

    Tree(int n) : n(n), lim(max(2, (int)sqrt(n))), gra(n + 1),
        kids(n + 1), par(n + 1), dep(n + 1), edg(n + 1),
        cost(n), child(n), head(n + 1), mx(n + 1, INT_MIN),
        mark(n + 1, false) {}

    void add(int a, int b, int c, int id) {
        gra[a].push_back({b, id});
        gra[b].push_back({a, id});
        cost[id] = c;
    }

    void bfs() {
        q.reserve(n);
        q.push_back(1);
        for (int i = 0; i < (int)q.size(); i++) {
            int now = q[i];
            for (auto [next, id] : gra[now]) {
                if (next == par[now]) continue;
                par[next] = now;
                dep[next] = dep[now] + 1;
                edg[next] = id;
                child[id] = next;
                q.push_back(next);
            }
        }
    }

    void blocks() {
        vector<int> sz(n + 1, 1);
        // Un nodo marcado separa los grupos que quedan debajo.
        for (int i = n - 1; i >= 0; i--) {
            int now = q[i];
            if (sz[now] >= lim || now == 1) mark[now] = true;
            else sz[par[now]] += sz[now];
        }

        // Guardamos el máximo hasta el ancestro marcado mas cercano.
        for (int now : q) {
            if (mark[now]) head[now] = now;
            else {
                int p = par[now];
                head[now] = head[p];
                mx[now] = max(mx[p], cost[edg[now]]);
                kids[p].push_back(now);
            }
        }
    }

    void refresh(int now) {
        mx[now] = max(mx[par[now]], cost[edg[now]]);
        for (int next : kids[now]) refresh(next);
    }

    void change(int id, int val) {
        cost[id] = val;
        int v = child[id];
        if (!mark[v]) refresh(v);
    }

    int query(int a, int b) {
        if (a == b) return 0;
        int ans = INT_MIN;

        // Saltamos solo hacia una marca que no quede encima del LCA.
        while (head[a] != head[b]) {
            if (dep[head[a]] < dep[head[b]]) swap(a, b);
            if (mark[a]) {
                ans = max(ans, cost[edg[a]]);
                a = par[a];
            } else {
                ans = max(ans, mx[a]);
                a = head[a];
            }
        }

        // Mismo ancestro marcado: usamos nuestro recorrido original.
        while (a != b) {
            if (dep[a] < dep[b]) swap(a, b);
            ans = max(ans, cost[edg[a]]);
            a = par[a];
        }
        return ans;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        Tree tr(n);
        for (int i = 1; i < n; i++) {
            int a, b, c;
            cin >> a >> b >> c;
            tr.add(a, b, c, i);
        }
        tr.bfs();
        tr.blocks();
        string op;
        while (cin >> op && op != "DONE") {
            int a, b;
            cin >> a >> b;
            if (op == "CHANGE") tr.change(a, b);
            else if (op == "QUERY") cout << tr.query(a, b) << '\n';
        }
    }
    return 0;
}
