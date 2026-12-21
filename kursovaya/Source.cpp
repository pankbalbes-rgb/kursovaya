#include <iostream>
#include <vector>
#include <queue>
#include <unordered_set>
#include <random>
#include <chrono>
#include <algorithm>
using namespace std;

const int INF = 1000000000;

struct Edge {
    int to;
    int w;
};
typedef vector<vector<Edge>> Graph;

int dijkstra(const Graph& g, int s, int t, vector<int>& d, vector<int>& p) {
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> q;
    d[s] = 0;
    q.push({ 0, s });
    while (!q.empty()) {
        int dist = q.top().first;
        int u = q.top().second;
        q.pop();
        if (dist > d[u]) continue;
        if (u == t) break;
        for (Edge e : g[u]) {
            if (d[u] + e.w < d[e.to]) {
                d[e.to] = d[u] + e.w;
                p[e.to] = u;
                q.push({ d[e.to], e.to });
            }
        }
    }
    return d[t];
}

bool dfs(const Graph& g, int u, int t, vector<char>& visited, vector<int>& p) {
    visited[u] = 1;
    if (u == t) return true;
    for (Edge e : g[u]) {
        if (!visited[e.to]) {
            p[e.to] = u;
            if (dfs(g, e.to, t, visited, p)) return true;
        }
    }
    return false;
}

Graph makeGraph(int n, int deg, mt19937& rng) {
    Graph g(n);
    unordered_set<long long> used;
    vector<int> order(n);
    for (int i = 0; i < n; i++) order[i] = i;
    shuffle(order.begin() + 1, order.end() - 1, rng);
    uniform_int_distribution<int> vert(0, n - 1);
    uniform_int_distribution<int> weight(1, 100);
    for (int i = 0; i + 1 < n; i++) {
        int u = order[i], v = order[i + 1];
        used.insert((long long)u * n + v);
        g[u].push_back({ v, weight(rng) });
    }
    int need = n * deg;
    int have = n - 1;
    while (have < need) {
        int u = vert(rng), v = vert(rng);
        if (u == v) continue;
        if (used.count((long long)u * n + v)) continue;
        used.insert((long long)u * n + v);
        g[u].push_back({ v, weight(rng) });
        have++;
    }
    for (int u = 0; u < n; u++) shuffle(g[u].begin(), g[u].end(), rng);
    return g;
}

long long pathLength(const Graph& g, const vector<int>& p, int s, int t) {
    long long len = 0;
    int v = t;
    while (v != s) {
        int u = p[v];
        for (Edge e : g[u]) {
            if (e.to == v) len += e.w;
        }
        v = u;
    }
    return len;
}

bool selfTest() {
    mt19937 rng(1);
    for (int test = 0; test < 1000; test++) {
        int n = 5 + test % 40;
        Graph g = makeGraph(n, 3, rng);
        vector<int> bf(n, INF);
        bf[0] = 0;
        for (int i = 0; i < n; i++)
            for (int u = 0; u < n; u++)
                for (Edge e : g[u])
                    if (bf[u] < INF && bf[u] + e.w < bf[e.to]) bf[e.to] = bf[u] + e.w;
        vector<int> d(n, INF), p(n, -1);
        if (dijkstra(g, 0, n - 1, d, p) != bf[n - 1]) return false;
        vector<char> vis(n, 0);
        vector<int> p2(n, -1);
        if (!dfs(g, 0, n - 1, vis, p2)) return false;
        if (pathLength(g, p2, 0, n - 1) < bf[n - 1]) return false;
    }
    return true;
}

void run(int n, int deg, int tests, mt19937& rng) {
    double timeD = 0, timeF = 0;
    double lenD = 0, lenF = 0;
    double shareD = 0, shareF = 0;
    for (int k = 0; k < tests; k++) {
        Graph g = makeGraph(n, deg, rng);
        int s = 0, t = n - 1;

        vector<int> d(n, INF), pd(n, -1), pf(n, -1);
        vector<char> vis(n, 0);

        auto a = chrono::high_resolution_clock::now();
        dijkstra(g, s, t, d, pd);
        auto b = chrono::high_resolution_clock::now();
        dfs(g, s, t, vis, pf);
        auto c = chrono::high_resolution_clock::now();

        timeD += chrono::duration_cast<chrono::nanoseconds>(b - a).count();
        timeF += chrono::duration_cast<chrono::nanoseconds>(c - b).count();
        lenD += pathLength(g, pd, s, t);
        lenF += pathLength(g, pf, s, t);

        int cntD = 0, cntF = 0;
        for (int v = 0; v < n; v++) {
            if (d[v] <= d[t]) cntD++;
            if (vis[v]) cntF++;
        }
        shareD += (double)cntD / n;
        shareF += (double)cntF / n;
    }
    cout << n << ";" << deg << ";" << timeD / tests / 1000.0 << ";" << timeF / tests / 1000.0
        << ";" << lenD / tests << ";" << lenF / tests
        << ";" << shareD / tests << ";" << shareF / tests << endl;
}

int main() {
    if (!selfTest()) {
        cout << "Ошибка: тест корректности не пройден" << endl;
        return 1;
    }
    cout << "TEST_OK" << endl;
    mt19937 rng(12345);
    cout << "EXP1" << endl;
    int sizes[] = { 10, 20, 50, 100, 200, 500, 1000, 2000, 5000, 10000 };
    for (int n : sizes) run(n, 5, 500, rng);
    cout << "EXP2" << endl;
    int degs[] = { 2, 5, 10, 20, 50 };
    for (int deg : degs) run(2000, deg, 200, rng);
    return 0;
}
