#include <iostream>
#include <vector>
#include <string>
#include <utility>
#include <algorithm>
#include <climits>
using namespace std;

/*
 * Autor: Luis Isea | Carnet: 19-10175
 * Tarea 6 - QTREE (SPOJ)
 *
 * BFS desde la raiz para guardar padre, profundidad y arista.
 * QUERY: igualar profundidades y subir hasta el ancestro comun.
 * Consultar los pesos actuales mientras recorremos el camino.
 * CHANGE: modificar el costo por ID sin reconstruir el arbol.
 */

void bfs(const vector<vector<pair<int, int>>> &gra,
         vector<int> &par, vector<int> &dep, vector<int> &edg) {
    vector<int> q;
    q.reserve(gra.size());
    q.push_back(1);

    for (int i = 0; i < (int)q.size(); i++) {
        int now = q[i];

        for (auto [next, id] : gra[now]) {
            if (next == par[now]) continue;

            par[next] = now;
            dep[next] = dep[now] + 1;
            edg[next] = id;
            q.push_back(next);
        }
    }
}

int query(int a, int b, const vector<int> &par,
          const vector<int> &dep, const vector<int> &edg,
          const vector<int> &cost) {
    if (a == b) return 0;
    int ans = INT_MIN;

    // Igualamos las profundidades antes de subir juntos.
    while (dep[a] > dep[b]) {
        ans = max(ans, cost[edg[a]]);
        a = par[a];
    }

    while (dep[b] > dep[a]) {
        ans = max(ans, cost[edg[b]]);
        b = par[b];
    }

    // El primer nodo donde coinciden es el ancestro comun.
    while (a != b) {
        ans = max(ans, cost[edg[a]]);
        ans = max(ans, cost[edg[b]]);
        a = par[a];
        b = par[b];
    }

    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;

    while (t--) {
        int n;
        cin >> n;

        vector<vector<pair<int, int>>> gra(n + 1);
        vector<int> cost(n);
        vector<int> par(n + 1), dep(n + 1), edg(n + 1);

        for (int i = 1; i < n; i++) {
            int a, b, c;
            cin >> a >> b >> c;
            gra[a].push_back({b, i});
            gra[b].push_back({a, i});
            cost[i] = c;
        }

        bfs(gra, par, dep, edg);

        string op;
        while (cin >> op && op != "DONE") {
            int a, b;
            cin >> a >> b;

            if (op == "CHANGE") cost[a] = b;
            else if (op == "QUERY") {
                cout << query(a, b, par, dep, edg, cost) << '\n';
            }
        }
    }

    return 0;
}
