#include <bits/stdc++.h>
using namespace std;

const int N = 300005, GONE = -1e9;
int n, h[N], L[N], R[N], par[N], sz[N];
vector<int> kids[N];                    // дети, в которых сейчас кто-то стоит
int place[N];                           // место вершины в списке у предка

// Фишка — это турист с номером L[v] своей начальной вершины v.
// Дерево отрезков хранит текущую глубину каждой фишки, у удалённых — GONE.
int mx[1 << 20], add_[1 << 20], start_[N];

void build(int t, int l, int r) {
    if (l == r) { mx[t] = start_[l]; return; }
    int m = (l + r) / 2;
    build(2 * t, l, m), build(2 * t + 1, m + 1, r);
    mx[t] = max(mx[2 * t], mx[2 * t + 1]);
}
void push(int t) {
    for (int s : {2 * t, 2 * t + 1}) mx[s] += add_[t], add_[s] += add_[t];
    add_[t] = 0;
}
void add(int t, int l, int r, int a, int b, int x) {    // прибавить x на [a, b]
    if (b < l || r < a) return;
    if (a <= l && r <= b) { mx[t] += x, add_[t] += x; return; }
    push(t);
    int m = (l + r) / 2;
    add(2 * t, l, m, a, b, x), add(2 * t + 1, m + 1, r, a, b, x);
    mx[t] = max(mx[2 * t], mx[2 * t + 1]);
}
int first(int t, int l, int r, int a, int x) {          // первая фишка с номером >= a и глубиной >= x
    if (r < a || mx[t] < x) return -1;
    if (l == r) return l;
    push(t);
    int m = (l + r) / 2, i = first(2 * t, l, m, a, x);
    return i != -1 ? i : first(2 * t + 1, m + 1, r, a, x);
}

int group_[N], boss[N], groups;                         // группа фишки и СНМ групп
int leader(int x) { return boss[x] == x ? x : boss[x] = leader(boss[x]); }

void join(int keep, int gone) {                         // фишки встретились, gone исчезает
    int a = group_[keep], b = group_[gone];
    if (!a) group_[keep] = b;
    else if (b && leader(a) != leader(b)) boss[leader(b)] = leader(a), groups--;
    add(1, 0, n - 1, gone, gone, GONE);
}
int standing(int v) { return first(1, 0, n - 1, L[v], h[v]); }  // кто сейчас стоит в v

int main() {
    scanf("%d", &n);
    for (int v = 2; v <= n; v++) {
        scanf("%d", &par[v]);
        h[v] = h[par[v]] + 1;
        place[v] = kids[par[v]].size();
        kids[par[v]].push_back(v);
    }
    for (int v = n; v >= 1; v--) sz[v]++, sz[par[v]] += sz[v];
    vector<int> next_(n + 1, 0), at(n);                 // порядок обхода без рекурсии
    for (int v = 1; v <= n; v++) {
        L[v] = (v == 1) ? 0 : next_[par[v]];
        R[v] = L[v] + sz[v] - 1;
        next_[v] = L[v] + 1;
        if (v > 1) next_[par[v]] += sz[v];
        at[L[v]] = v;
        start_[L[v]] = h[v];
    }
    build(1, 0, n - 1);
    scanf("%d", &groups);
    for (int g = 1, k, v; g <= groups; g++) {
        boss[g] = g;
        for (scanf("%d", &k); k--;) scanf("%d", &v), group_[L[v]] = g;
    }
    set<int> leaves, forks;                             // листья и развилки занятой части, по номеру L
    for (int v = 1; v <= n; v++) {
        if (kids[v].empty()) leaves.insert(L[v]);
        if (kids[v].size() >= 2) forks.insert(L[v]);
    }

    int q;
    scanf("%d", &q);
    while (q--) {
        int v;
        scanf("%d", &v);
        if (!kids[v].empty()) {
            // ниже v: в развилке встречаются фишки из всех её детей
            for (auto it = forks.upper_bound(L[v]); it != forks.end() && *it <= R[v]; ++it) {
                vector<int> t;
                for (int c : kids[at[*it]]) t.push_back(standing(c));
                swap(t[0], *min_element(t.begin(), t.end()));       // остаётся самая левая
                for (size_t i = 1; i < t.size(); i++) join(t[0], t[i]);
            }
            // в самой v фишка стоит на месте, к ней приходят фишки детей
            int me = standing(v);
            for (int c : kids[v]) join(me, standing(c));
            // остальные фишки ниже v поднимаются: это конец отрезка [L, R]
            int i = first(1, 0, n - 1, L[v], h[v] + 1);
            if (i != -1 && i <= R[v]) add(1, 0, n - 1, i, R[v], -1);
            // листья ниже v опустели
            vector<int> gone(leaves.upper_bound(L[v]), leaves.upper_bound(R[v]));
            for (int l : gone) {
                int u = at[l], p = par[u], last = kids[p].back();
                leaves.erase(l);
                kids[p][place[u]] = last, place[last] = place[u];
                kids[p].pop_back();
                if (kids[p].size() == 1) forks.erase(L[p]);
                if (kids[p].empty()) leaves.insert(L[p]);
            }
        }
        printf("%d\n", groups);
    }
}
