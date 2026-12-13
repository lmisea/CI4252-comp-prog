#include <iostream>
#include <vector>
#include <utility>
#include <algorithm>
#include <climits>
#include <string>
using namespace std;

/*
 * Autor: Luis Isea | Carnet: 19-10175
 * Tarea 6 - QTREE (SPOJ)
 * Alternativa con LLM: HLD ponderada y árboles binarios de máximos.
 * QUERY y CHANGE: O(log n) en el peor caso. Memoria: O(n).
 */

constexpr int NEG = INT_MIN;

struct Node {
    int l = 0, r = 0, p = 0;
    int val = NEG, mx = NEG;
};

struct Tree {
    int n;
    vector<int> par, dep, head, pos, rt, edge;
    vector<Node> bt;

    explicit Tree(int n) : n(n), par(n + 1), dep(n + 1),
        head(n + 1), pos(n + 1), rt(n + 1), edge(n), bt(n + 1) {}

    // Máximo del subárbol binario, no del subárbol original.
    int pull(int x) const {
        return max(bt[x].val, max(bt[bt[x].l].mx, bt[bt[x].r].mx));
    }

    // Construye el árbol de una cadena usando la mediana ponderada.
    // Los indices mantienen el orden de los nodos en la cadena.
    int make(int l, int r, int p, const vector<int>& pre) {
        if (l > r) return 0;
        int sum = pre[r] - pre[l - 1];
        int mid = pre[l - 1] + (sum + 1) / 2;
        int x = int(lower_bound(pre.begin() + l, pre.begin() + r + 1, mid)
                    - pre.begin());
        bt[x].p = p;
        bt[x].l = make(l, x - 1, x, pre);
        bt[x].r = make(x + 1, r, x, pre);
        bt[x].mx = pull(x);
        return x;
    }

    void build(const vector<vector<pair<int, int>>>& g,
               const vector<int>& cost) {
        vector<int> sz(n + 1, 1), hv(n + 1), in(n + 1);
        vector<int> ord, st, pre(n + 1);
        sz[0] = 0;
        ord.reserve(n);
        st.reserve(n);
        st.push_back(1);

        // DFS iterativo: orienta las aristas y registra el hijo de cada una.
        while (!st.empty()) {
            int u = st.back();
            st.pop_back();
            ord.push_back(u);
            for (auto [v, id] : g[u]) {
                if (v == par[u]) continue;
                par[v] = u;
                dep[v] = dep[u] + 1;
                in[v] = id;
                edge[id] = v;
                st.push_back(v);
            }
        }

        // De abajo hacia arriba: tamaño y mayor hijo de cada subárbol.
        for (int i = n - 1; i > 0; --i) {
            int u = ord[i], p = par[u];
            sz[p] += sz[u];
            if (sz[u] > sz[hv[p]]) hv[p] = u;
        }

        // Cada cadena se guarda en posiciones consecutivas.
        int k = 0;
        for (int h : ord) {
            if (par[h] && hv[par[h]] == h) continue;
            int l = k + 1;
            for (int u = h; u; u = hv[u]) {
                head[u] = h;
                pos[u] = ++k;
                // El valor representa la arista que une u con su padre.
                bt[k].val = par[u] ? cost[in[u]] : NEG;
                // Peso estructural: incluye u y todas sus ramas ligeras.
                pre[k] = pre[k - 1] + sz[u] - sz[hv[u]];
            }
            rt[h] = make(l, k, 0, pre);
        }
    }

    // Máximo desde el inicio de la cadena hasta la posición x, inclusive.
    int prefix(int x) const {
        int ans = max(bt[x].val, bt[bt[x].l].mx);
        for (int p = bt[x].p; p; x = p, p = bt[x].p) {
            if (bt[p].r == x)
                ans = max(ans, max(bt[p].val, bt[bt[p].l].mx));
        }
        return ans;
    }

    // Máximo de un intervalo interno [l, r] de una misma cadena.
    int range(int x, int l, int r) const {
        if (l > r) return NEG;
        // Busca un nodo que separe ambos extremos del intervalo.
        while (x && (x < l || x > r))
            x = x < l ? bt[x].r : bt[x].l;
        if (!x) return NEG;
        int ans = bt[x].val;
        // Sufijo del hijo izquierdo: incluye subárboles completos a la derecha.
        for (int y = bt[x].l; y;) {
            if (y < l) y = bt[y].r;
            else {
                ans = max(ans, max(bt[y].val, bt[bt[y].r].mx));
                y = bt[y].l;
            }
        }
        // Prefijo del hijo derecho: incluye subárboles completos a la izquierda.
        for (int y = bt[x].r; y;) {
            if (y > r) y = bt[y].l;
            else {
                ans = max(ans, max(bt[y].val, bt[bt[y].l].mx));
                y = bt[y].r;
            }
        }
        return ans;
    }

    void change(int id, int val) {
        int x = pos[edge[id]];
        bt[x].val = val;
        // Solo se actualizan los ancestros del árbol binario de la cadena.
        for (; x; x = bt[x].p) {
            int mx = pull(x);
            if (mx == bt[x].mx) break; // El cambio no afecta a los ancestros.
            bt[x].mx = mx;
        }
    }

    int query(int a, int b) const {
        if (a == b) return 0;
        int ans = NEG;
        // Se procesa primero la cadena cuyo inicio esta mas profundo.
        while (head[a] != head[b]) {
            if (dep[head[a]] < dep[head[b]]) swap(a, b);
            ans = max(ans, prefix(pos[a]));
            a = par[head[a]];
        }
        // En la ultima cadena, el nodo superior es el ancestro común.
        // Se excluye su arista entrante porque no pertenece al camino.
        if (dep[a] > dep[b]) swap(a, b);
        return max(ans, range(rt[head[a]], pos[a] + 1, pos[b]));
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        int n;
        cin >> n;
        Tree tr(n);
        // La lista de adyacencia y los costos iniciales solo sirven al construir.
        {
            vector<vector<pair<int, int>>> g(n + 1);
            vector<int> cost(n);
            for (int i = 1; i < n; ++i) {
                int a, b, c;
                cin >> a >> b >> c;
                g[a].push_back({b, i});
                g[b].push_back({a, i});
                cost[i] = c;
            }
            tr.build(g, cost);
        }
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
