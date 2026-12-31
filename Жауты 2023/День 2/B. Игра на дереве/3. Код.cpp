#include <iostream>
#include <vector>
using namespace std;

int n, q;
vector<int> g[100005];
int up[17][100005], dep[100005], sub[100005];
int color[100005];                    // 1 красная, 2 синяя, 0 свободная
int A, B, left_part, len;             // путь от A к B: длина до общего предка и вся длина

void dfs(int v, int p) {
    up[0][v] = p;
    dep[v] = dep[p] + 1;
    sub[v] = 1;
    for (int j = 1; j < 17; j++) up[j][v] = up[j - 1][up[j - 1][v]];
    for (int u : g[v])
        if (u != p) {
            dfs(u, v);
            sub[v] += sub[u];
        }
}

int climb(int v, int k) {             // подняться от v на k рёбер
    for (int j = 0; j < 17; j++)
        if (k >> j & 1) v = up[j][v];
    return v;
}

int lca(int a, int b) {
    if (dep[a] < dep[b]) swap(a, b);
    a = climb(a, dep[a] - dep[b]);
    if (a == b) return a;
    for (int j = 16; j >= 0; j--)
        if (up[j][a] != up[j][b]) {
            a = up[j][a];
            b = up[j][b];
        }
    return up[0][a];
}

int at(int k) {                       // k-я вершина пути от A к B
    if (k <= left_part) return climb(A, k);
    return climb(B, len - k);
}

int side(int a, int b) {              // разрезали ребро a-b: сколько вершин на стороне a
    if (up[0][a] == b) return sub[a];
    return n - sub[b];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> n;
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    dfs(1, 0);
    cin >> q;
    while (q--) {
        int cnt[3], ans = -1;
        vector<int> all;
        for (int c = 1; c <= 2; c++) {
            cin >> cnt[c];
            for (int i = 0; i < cnt[c]; i++) {
                int v;
                cin >> v;
                color[v] = c;
                all.push_back(v);
            }
        }
        if (cnt[1] > 0 && cnt[2] > 0) {
            A = all[0];
            B = all.back();
            int c = lca(A, B);
            left_part = dep[A] - dep[c];
            len = left_part + dep[B] - dep[c];
            int x = 0, y = len;       // последняя красная и первая синяя на пути
            for (int s = 1 << 16; s > 0; s /= 2) {
                if (x + s <= len && color[at(x + s)] == 1) x += s;
                if (y - s >= 0 && color[at(y - s)] == 2) y -= s;
            }
            int m = y - x - 1;        // столько свободных вершин между ними
            if (m == 1) {             // занимаем её и забираем синюю
                color[at(x + 1)] = 1;
                color[at(y)] = 1;
                all.push_back(at(x + 1));
            }
            if (m >= 2) {             // бежим навстречу, пока не останется две
                int go1 = (m - 1) / 2, go2 = (m - 2) / 2;
                x += go1;
                int mine = side(at(x), at(x + 1)), his = side(at(x + 3), at(x + 2));
                int a = mine - cnt[1] - go1, b = his - cnt[2] - go2;   // запасы
                bool win = a > b;                 // ходит красный
                if (m % 2 == 1) win = a >= b;     // ходит синий
                ans = win ? n - his : mine;
            }
        }
        if (ans == -1) {              // цвета встретились: каждый докрашивает своё
            ans = 0;
            for (int v : all) {
                int p = up[0][v];
                if (color[v] == 1) ans += color[p] ? sub[v] : n;
                if (color[p] == 1) ans -= sub[v];
            }
        }
        cout << ans << ":" << n - ans << "\n";
        for (int v : all) color[v] = 0;
    }
}
