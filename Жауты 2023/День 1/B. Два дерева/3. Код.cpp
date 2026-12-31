#include <bits/stdc++.h>
using namespace std;

const int N = 500005;
int n;
vector<int> g1[N], g2[N];                // первое и второе дерево
int a[N], b[N];                          // размеры поддеревьев, если корень в вершине 1
int p[N], heavy[N], head[N], pos[N], timer;      // второе дерево: предок, тяжёлый сын, начало пути, номер
int piece[N];                            // кусок первого дерева без x, в котором лежит корень
int out[N], in[N], all;                  // подходит ли x: корень снаружи, корень под тяжёлым сыном
int t[N], ans[N];

void dfs1(int v, int par) {
    a[v] = 1;
    for (int u : g1[v])
        if (u != par) {
            dfs1(u, v);
            a[v] += a[u];
        }
}

void dfs2(int v, int par) {
    p[v] = par;
    b[v] = 1;
    for (int u : g2[v])
        if (u != par) {
            dfs2(u, v);
            b[v] += b[u];
            if (b[u] > b[heavy[v]]) heavy[v] = u;
        }
}

void cut(int v, int h) {                 // вершины одного тяжёлого пути получают номера подряд
    head[v] = h;
    pos[v] = ++timer;
    if (heavy[v]) cut(heavy[v], h);
    for (int u : g2[v])
        if (u != p[v] && u != heavy[v]) cut(u, u);
}

void add(int i, int d) {
    for (; i <= n; i += i & -i) t[i] += d;
}

int get(int i) {
    int s = 0;
    for (; i > 0; i -= i & -i) s += t[i];
    return s;
}

void update(int x, int size) {           // кусок с корнем в первом дереве стал размера size
    piece[x] = size;
    int o = size < n - b[x];             // корень снаружи
    int i = size < b[heavy[x]];          // корень под тяжёлым сыном
    if (i - o != in[x] - out[x]) add(pos[x], (i - o) - (in[x] - out[x]));
    all += o - out[x];
    out[x] = o;
    in[x] = i;
}

int count(int v) {                       // разность, если корень в вершине v
    int s = all;
    int x = v, last = 0;
    while (x) {
        s += get(pos[x] - 1) - get(pos[head[x]] - 1);    // выше по тяжёлому пути
        s -= out[x];
        if (last && piece[x] < b[last]) s++;             // корень под лёгким сыном last
        last = head[x];
        x = p[last];
    }
    return s;
}

void walk(int v, int par) {              // корень гуляет по первому дереву
    ans[v] = count(v);
    for (int u : g1[v])
        if (u != par) {
            update(v, a[u]);             // спускаемся в u
            walk(u, v);
        }
    update(v, n - a[v]);                 // уходим вверх
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> n;
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        g1[u].push_back(v);
        g1[v].push_back(u);
    }
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        g2[u].push_back(v);
        g2[v].push_back(u);
    }
    dfs1(1, 0);
    dfs2(1, 0);
    cut(1, 1);
    for (int x = 1; x <= n; x++) update(x, n - a[x]);
    walk(1, 0);
    for (int v = 1; v <= n; v++) cout << ans[v] << " ";
}
