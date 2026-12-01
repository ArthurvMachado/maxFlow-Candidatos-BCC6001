#include <bits/stdc++.h>
using namespace std;

struct Edge { int to, cap, flow; };

struct Dinic {
    vector<Edge> es;
    vector<vector<int>> g;
    vector<int> level, it;
    Dinic(int n) : g(n), level(n), it(n) {}
    int addEdge(int u, int v, int cap) {
        es.push_back({v, cap, 0}); g[u].push_back(es.size() - 1);
        es.push_back({u, 0, 0});   g[v].push_back(es.size() - 1);
        return es.size() - 2;
    }
    bool bfs(int s, int t) {
        fill(level.begin(), level.end(), -1);
        queue<int> q; q.push(s); level[s] = 0;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int id : g[u]) {
                Edge &e = es[id];
                if (level[e.to] < 0 && e.cap - e.flow > 0) {
                    level[e.to] = level[u] + 1; q.push(e.to);
                }
            }
        }
        return level[t] >= 0;
    }
    int dfs(int u, int t, int f) {
        if (u == t) return f;
        for (int &i = it[u]; i < (int)g[u].size(); i++) {
            int id = g[u][i];
            Edge &e = es[id];
            if (level[e.to] == level[u] + 1 && e.cap - e.flow > 0) {
                int r = dfs(e.to, t, min(f, e.cap - e.flow));
                if (r > 0) { e.flow += r; es[id ^ 1].flow -= r; return r; }
            }
        }
        return 0;
    }
    int maxflow(int s, int t) {
        int total = 0;
        while (bfs(s, t)) {
            fill(it.begin(), it.end(), 0);
            while (int f = dfs(s, t, INT_MAX)) total += f;
        }
        return total;
    }
};

int main(int argc, char **argv) {
    string in = argc > 1 ? argv[1] : "candidatos-vagas.txt";
    string out = argc > 2 ? argv[2] : "saida.txt";
    ifstream fin(in);
    if (!fin) { cerr << "Nao foi possivel abrir " << in << "\n"; return 1; }

    int C, V, D, E;
    fin >> C >> V >> D >> E;
    vector<int> limite(D), vagaDep(V), vagaCap(V);
    for (int i = 0; i < D; i++) { int d, l; fin >> d >> l; limite[d] = l; }
    for (int i = 0; i < V; i++) { int v, d, c; fin >> v >> d >> c; vagaDep[v] = d; vagaCap[v] = c; }

    // indices: S=0, candidatos 1..C, vagas C+1..C+V, deptos C+V+1..C+V+D, T=C+V+D+1
    int S = 0, T = C + V + D + 1;
    auto nc = [&](int c) { return 1 + c; };
    auto nv = [&](int v) { return 1 + C + v; };
    auto nd = [&](int d) { return 1 + C + V + d; };
    Dinic G(T + 1);

    for (int c = 0; c < C; c++) G.addEdge(S, nc(c), 1);
    vector<array<int,3>> apt; // c, v, id da aresta
    for (int i = 0; i < E; i++) {
        int c, v; fin >> c >> v;
        apt.push_back({c, v, G.addEdge(nc(c), nv(v), 1)});
    }
    vector<int> eVagaDep(V);
    for (int v = 0; v < V; v++) eVagaDep[v] = G.addEdge(nv(v), nd(vagaDep[v]), vagaCap[v]);
    for (int d = 0; d < D; d++) G.addEdge(nd(d), T, limite[d]);

    int F = G.maxflow(S, T);

    // Recuperacao das alocacoes
    vector<int> aloc(C, -1);
    for (auto &a : apt)
        if (G.es[a[2]].flow == 1) aloc[a[0]] = a[1];

    vector<int> porVaga(V, 0), porDep(D, 0);
    int cnt = 0;
    for (int c = 0; c < C; c++)
        if (aloc[c] >= 0) { cnt++; porVaga[aloc[c]]++; porDep[vagaDep[aloc[c]]]++; }

    // Verificacao
    set<pair<int,int>> aptSet;
    for (auto &a : apt) aptSet.insert({a[0], a[1]});
    bool ok = (cnt == F);
    for (int c = 0; c < C; c++)
        if (aloc[c] >= 0 && !aptSet.count({c, aloc[c]})) ok = false;
    for (int v = 0; v < V; v++) if (porVaga[v] > vagaCap[v]) ok = false;
    for (int d = 0; d < D; d++) if (porDep[d] > limite[d]) ok = false;

    ofstream fo(out);
    fo << F << "\n";
    for (int c = 0; c < C; c++)
        if (aloc[c] >= 0) fo << c << " " << aloc[c] << "\n";
    fo << "DEPARTAMENTOS\n";
    for (int d = 0; d < D; d++) fo << d << " " << porDep[d] << "\n";

    cerr << "Fluxo maximo F = " << F << " | validacao: " << (ok ? "OK" : "FALHOU") << "\n";
    cerr << "Por vaga (vaga: alocados/capacidade):\n";
    for (int v = 0; v < V; v++)
        cerr << "  vaga " << v << " (dep " << vagaDep[v] << "): " << porVaga[v] << "/" << vagaCap[v] << "\n";
    cerr << "Por departamento (alocados/limite):\n";
    for (int d = 0; d < D; d++)
        cerr << "  dep " << d << ": " << porDep[d] << "/" << limite[d] << "\n";
    return ok ? 0 : 2;
}