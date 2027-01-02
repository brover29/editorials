#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

const int N = 100005;
int n, p;
vector<int> g[N];            // улицы из вершины, улица e и e ^ 1 это туда и обратно
int to[2 * N];               // куда ведёт улица e

vector<int> part;            // вершины части в порядке обхода
int up[N], dep[N], branch[N], cnt[N];
bool dead[N];                // вершина уже удалена

int sz[2 * N];               // сколько домов за улицей e
int nxt[17][2 * N];          // куда придём за 2^k шагов в тяжёлую сторону
long long sum[17][2 * N];    // сумма sz на этих шагах
int len[2 * N];              // сколько шагов от to[e] до центра части
long long win[2 * N];        // сколько экономят эти шаги
long long all[N], ans[N];

// обход части из вершины root
void walk(int root) {
    part = {root};
    up[root] = dep[root] = branch[root] = 0;
    for (int i = 0; i < (int)part.size(); i++) {
        int v = part[i];
        cnt[v] = 1;
        for (int e : g[v]) {
            int u = to[e];
            if (u == up[v] || dead[u]) continue;
            up[u] = v;
            dep[u] = dep[v] + 1;
            branch[u] = (v == root ? u : branch[v]);
            part.push_back(u);
        }
    }
    for (int i = (int)part.size() - 1; i > 0; i--)
        cnt[up[part[i]]] += cnt[part[i]];
}

// для каждой улицы e: лучшее место для школы в части за ней
void centers() {
    int none = 2 * n - 2;    // номер «дальше идти некуда»
    sz[none] = 0;
    nxt[0][none] = none;
    for (int v = 1; v <= n; v++) {
        int x = none, y = none;                  // две самые тяжёлые улицы
        for (int e : g[v]) {
            if (sz[e] > sz[x]) y = x, x = e;
            else if (sz[e] > sz[y]) y = e;
        }
        for (int e : g[v]) nxt[0][e ^ 1] = (e == x ? y : x);
    }
    for (int e = 0; e <= none; e++) sum[0][e] = sz[nxt[0][e]];
    for (int k = 1; k < 17; k++)
        for (int e = 0; e <= none; e++) {
            int mid = nxt[k - 1][e];
            nxt[k][e] = nxt[k - 1][mid];
            sum[k][e] = sum[k - 1][e] + sum[k - 1][mid];
        }
    for (int e = 0; e < none; e++) {
        int f = e;
        len[e] = win[e] = 0;
        for (int k = 16; k >= 0; k--)
            if (2 * sz[nxt[k][f]] > sz[e]) {     // там больше половины
                len[e] += 1 << k;
                win[e] += 2 * sum[k][f] - ((long long)sz[e] << k);
                f = nxt[k][f];
            }
    }
}

int deep;                      // самая большая глубина в части
long long best[N], other[N];   // лучшая экономия и лучшая из другой ветки
int who[N];                    // из какой ветки best

// предложение x для всех на глубине d, пришло из ветки b
void offer(int d, int b, long long x) {
    if (d < 0 || d > deep) return;
    if (b != who[d] && x > best[d]) {
        other[d] = best[d];
        best[d] = x;
        who[d] = b;
    } else if (b == who[d]) {
        best[d] = max(best[d], x);
    } else {
        other[d] = max(other[d], x);
    }
}

void split(int c) {
    walk(c);
    for (int v : part)
        if (2 * cnt[v] >= (int)part.size()) c = v;     // центр части
    walk(c);
    deep = dep[part.back()];
    for (int d = 0; d <= deep; d++) best[d] = other[d] = who[d] = 0;
    for (int y : part)
        for (int e : g[y]) {
            if (to[e] == up[y]) continue;              // ведёт к центру
            int b = (y == c ? to[e] : branch[y]);
            for (int d = max(0, len[e] - 1); d <= len[e] + 1; d++)
                offer(d - dep[y], b, win[e] + (d + 1LL) * sz[e]);
        }
    for (int a : part) {
        int d = dep[a];
        long long x = (who[d] == branch[a] ? other[d] : best[d]);
        ans[a] = min(ans[a], all[a] - x);
    }
    dead[c] = true;
    for (int e : g[c])
        if (!dead[to[e]]) split(to[e]);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int t;
    cin >> t;
    while (t--) {
        cin >> n >> p;
        for (int v = 1; v <= n; v++) g[v].clear(), dead[v] = false;
        for (int e = 0; e < 2 * n - 2; e += 2) {
            cin >> to[e + 1] >> to[e];
            g[to[e + 1]].push_back(e);
            g[to[e]].push_back(e + 1);
        }
        walk(1);
        all[1] = 0;
        for (int v : part) all[1] += dep[v];
        for (int v : part) {
            if (v != 1) all[v] = all[up[v]] + n - 2 * cnt[v];
            for (int e : g[v]) sz[e] = (to[e] == up[v] ? n - cnt[v] : cnt[to[e]]);
        }
        centers();
        for (int v = 1; v <= n; v++) ans[v] = all[v];
        split(1);
        if (p == 1) cout << *min_element(ans + 1, ans + n + 1) << "\n";
        if (p == 2) cout << ans[1] << "\n";
        if (p == 3)
            for (int v = 1; v <= n; v++) cout << ans[v] << " \n"[v == n];
    }
}
