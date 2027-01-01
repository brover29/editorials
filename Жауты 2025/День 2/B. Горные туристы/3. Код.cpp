#include <iostream>
#include <set>
using namespace std;

const int GONE = -1000000000;       // глубина исчезнувшей фишки
int n, groups;
int up[300005], h[300005];          // предок и глубина
int fin[300005];                    // v и всё, что ниже, это номера от v до fin[v]
set<int> kids[300005];              // дети, в которых сейчас кто-то стоит
set<int> forks, leaves;             // развилки и листья, по возрастанию номера

// Дерево отрезков: текущая глубина каждой фишки, в узле хранится максимум.
int mx[1200005], extra[1200005];

void add(int t, int l, int r, int a, int b, int x) {    // прибавить x фишкам с a по b
    if (b < l || r < a) return;
    if (a <= l && r <= b) {
        mx[t] += x;
        extra[t] += x;
        return;
    }
    int m = (l + r) / 2;
    add(2 * t, l, m, a, b, x);
    add(2 * t + 1, m + 1, r, a, b, x);
    mx[t] = max(mx[2 * t], mx[2 * t + 1]) + extra[t];
}

// первая фишка с номером не меньше a и глубиной не меньше d
int leftmost(int t, int l, int r, int a, int d) {
    if (r < a || mx[t] < d) return 0;
    if (l == r) return l;
    int m = (l + r) / 2;
    int x = leftmost(2 * t, l, m, a, d - extra[t]);
    if (x == 0) x = leftmost(2 * t + 1, m + 1, r, a, d - extra[t]);
    return x;
}

int standing(int v) {               // какая фишка сейчас стоит в вершине v
    return leftmost(1, 1, n, v, h[v]);
}

int team[300005], boss[300005];     // группа фишки и склейка групп

int leader(int g) {
    while (boss[g] != g) {
        boss[g] = boss[boss[g]];
        g = boss[g];
    }
    return g;
}

void meet(int a, int b) {           // фишки встретились: a остаётся, b исчезает
    if (team[a] == 0) team[a] = team[b];
    else if (team[b] != 0) {
        int x = leader(team[a]), y = leader(team[b]);
        if (x != y) {
            boss[y] = x;
            groups--;
        }
    }
    add(1, 1, n, b, b, GONE);
}

int after(set<int>& s, int v) {     // первый номер в списке после v
    auto it = s.upper_bound(v);
    return it == s.end() ? n + 1 : *it;
}

void event(int v) {
    if (kids[v].empty()) return;
    // развилки ниже v
    for (int f = after(forks, v); f <= fin[v]; f = after(forks, f)) {
        int keep = 0;
        for (int c : kids[f]) {
            int x = standing(c);
            if (keep == 0) keep = x;            // самая левая остаётся
            else meet(keep, x);                 // остальные исчезают
        }
    }
    int me = standing(v);                   // фишка в v стоит на месте
    for (int c : kids[v]) meet(me, standing(c));

    int x = leftmost(1, 1, n, v, h[v] + 1); // кто ещё ниже, поднимаются
    if (x != 0 && x <= fin[v]) add(1, 1, n, x, fin[v], -1);

    // листья ниже v
    for (int u = after(leaves, v); u <= fin[v]; u = after(leaves, u)) {
        int p = up[u];
        leaves.erase(u);
        kids[p].erase(u);
        if (kids[p].size() == 1) forks.erase(p);    // больше не развилка
        if (kids[p].empty()) leaves.insert(p);      // теперь это лист
    }
}

int p[300005], id[300005], nxt[300005], cnt[300005];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> n;
    for (int i = 2; i <= n; i++) cin >> p[i];
    for (int i = n; i >= 1; i--) {
        cnt[i]++;
        cnt[p[i]] += cnt[i];
    }
    nxt[0] = 1;                     // новые номера: в порядке обхода в глубину
    for (int i = 1; i <= n; i++) {
        id[i] = nxt[p[i]];
        nxt[p[i]] += cnt[i];
        nxt[i] = id[i] + 1;
        int v = id[i];
        fin[v] = v + cnt[i] - 1;
        if (i > 1) {
            up[v] = id[p[i]];
            h[v] = h[up[v]] + 1;
            kids[up[v]].insert(v);
        }
    }
    for (int v = 1; v <= n; v++) {
        add(1, 1, n, v, v, h[v]);
        if (kids[v].size() >= 2) forks.insert(v);
        if (kids[v].empty()) leaves.insert(v);
    }
    cin >> groups;
    for (int g = 1, m = groups; g <= m; g++) {
        boss[g] = g;
        int k, x;
        cin >> k;
        while (k--) {
            cin >> x;
            team[id[x]] = g;
        }
    }
    int q, v;
    cin >> q;
    while (q--) {
        cin >> v;
        event(id[v]);
        cout << groups << "\n";
    }
}
