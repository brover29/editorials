#include <bits/stdc++.h>
using namespace std;

vector<int> dsu;
int find(int v) { return dsu[v] == v ? v : dsu[v] = find(dsu[v]); }

struct Level { int group, ring, walked; };      // группа, её текущее кольцо, сколько по нему прошли

int main() {
    int L, m, q;
    scanf("%d %d %d", &L, &m, &q);
    vector<int> a(m), b(m), x(q), y(q), pts;
    for (int i = 0; i < m; i++) scanf("%d %d", &a[i], &b[i]), pts.push_back(a[i]), pts.push_back(b[i]);
    for (int i = 0; i < q; i++) scanf("%d %d", &x[i], &y[i]), pts.push_back(x[i]), pts.push_back(y[i]);
    sort(pts.begin(), pts.end());               // нужны только концы дорог и города из запросов
    pts.erase(unique(pts.begin(), pts.end()), pts.end());
    int n = pts.size();
    auto id = [&](int p) { return int(lower_bound(pts.begin(), pts.end(), p) - pts.begin()); };

    // 1. склеиваем пересекающиеся дороги в группы
    vector<int> last(n);                        // где кончается самая длинная дорога группы
    vector<vector<int>> from(n);                // начала дорог, которые кончаются в этом городе
    for (int i = 0; i < n; i++) last[i] = i;
    for (int i = 0; i < m; i++) {
        int s = id(a[i]), t = id(b[i]);
        last[s] = max(last[s], t);
        from[t].push_back(s);
    }
    dsu.resize(n);
    iota(dsu.begin(), dsu.end(), 0);
    vector<int> open;                           // стек групп, которые ещё не закончились
    for (int p = 0; p < n; p++) {
        open.push_back(p);
        for (int s : from[p])
            while (find(s) != find(p)) {        // всё, что в стеке выше начала дороги, она пересекает
                int u = open.back();
                open.pop_back();
                int v = open.back();
                dsu[u] = v;
                last[v] = max(last[v], last[u]);
            }
        while (!open.empty() && last[open.back()] <= p) open.pop_back();
    }

    // 2. идём по кругу и строим дерево: группа висит на кольце, кольцо принадлежит группе повыше
    vector<int> c(n), rest(n, 0);               // группа города и сколько её городов впереди
    for (int i = 0; i < n; i++) c[i] = find(i), rest[c[i]]++;
    const int LG = 19;
    vector<vector<int>> up(LG, vector<int>(n, c[0]));
    vector<int> dep(n, 0), ring(n, -1), pos(n, 0), dist(n, 0), len = {0}, order;
    vector<Level> path = {{c[0], 0, 0}};
    rest[c[0]]--;
    for (int i = 1; i < n; i++) {
        int g = c[i];
        Level& top = path.back();
        top.walked += pts[i] - pts[i - 1];
        if (g == top.group) {                   // кольцо замкнулось, начинаем следующее
            len[top.ring] = top.walked;
            top.ring = len.size(), top.walked = 0;
        } else {                                // новая группа на текущем кольце
            up[0][g] = top.group, ring[g] = top.ring, pos[g] = top.walked;
            dep[g] = dep[top.group] + 1;
            order.push_back(g);
            path.push_back({g, (int)len.size(), 0});
        }
        len.push_back(0);
        if (--rest[g] == 0 && g != c[0]) path.pop_back();
    }
    len[path[0].ring] = path[0].walked + (L - (pts[n - 1] - pts[0]));
    for (int v : order) {                       // предки в этом порядке идут раньше потомков
        dist[v] = dist[up[0][v]] + min(pos[v], len[ring[v]] - pos[v]);
        for (int j = 1; j < LG; j++) up[j][v] = up[j - 1][up[j - 1][v]];
    }

    // 3. запрос: поднимаемся до общей группы или до общего кольца
    for (int i = 0; i < q; i++) {
        int u = c[id(x[i])], v = c[id(y[i])], sum = dist[u] + dist[v];
        if (dep[u] < dep[v]) swap(u, v);
        for (int j = LG - 1; j >= 0; j--)
            if (dep[u] - (1 << j) >= dep[v]) u = up[j][u];
        if (u != v)
            for (int j = LG - 1; j >= 0; j--)
                if (up[j][u] != up[j][v]) u = up[j][u], v = up[j][v];
        if (u != v && ring[u] == ring[v]) {     // висят на одном кольце: идём по нему короче
            int d = abs(pos[u] - pos[v]);
            printf("%d\n", sum - dist[u] - dist[v] + min(d, len[ring[u]] - d));
        } else {
            printf("%d\n", sum - 2 * dist[u == v ? u : up[0][u]]);
        }
    }
}
