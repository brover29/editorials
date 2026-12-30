#include <bits/stdc++.h>
using namespace std;

vector<int> adj[200005];
bool cut_[200005];                  // уже пройденные центры
bool lamp[200005];
int par_[200005], sz[200005];
bool odd_[200005];                  // нечётно ли число горящих лампочек в поддереве

struct Part {                       // часть дерева рядом с центром
    int v, size;                    // соседняя с центром вершина и размер части
    bool up;                        // через эту часть мы вошли
    bool odd, top;                  // чётность горящих и лампочка вершины v
};

// Центр части, в которой лежит start. Из двух центров берём ближний к start.
int findCenter(int start, bool first, vector<Part>& parts) {
    vector<int> order = {start};
    par_[start] = -1;
    for (int i = 0; i < (int)order.size(); i++)
        for (int u : adj[order[i]])
            if (u != par_[order[i]] && !cut_[u]) par_[u] = order[i], order.push_back(u);
    int total = order.size();
    for (int v : order) sz[v] = 1, odd_[v] = lamp[v];
    for (int i = total - 1; i > 0; i--) {
        int v = order[i], p = par_[v];
        sz[p] += sz[v];
        odd_[p] = odd_[p] ^ odd_[v];
    }
    int c = start;
    for (bool moved = true; moved;) {
        moved = false;
        for (int u : adj[c])
            if (u != par_[c] && !cut_[u] && 2 * sz[u] > total) {
                c = u;
                moved = true;
                break;
            }
    }
    parts.clear();
    for (int u : adj[c]) {
        if (cut_[u]) continue;
        if (u == par_[c])
            parts.push_back({u, total - sz[c], !first, bool(odd_[start] ^ odd_[c]), lamp[u]});
        else
            parts.push_back({u, sz[u], false, odd_[u], lamp[u]});
    }
    sort(parts.begin(), parts.end(), [](const Part& a, const Part& b) {
        return a.size != b.size ? a.size > b.size : a.up > b.up;
    });
    return c;
}

// Куда идти из центра: номер части или -1 (секретный дом — сам центр)
int choose(const vector<Part>& p, bool centerLamp) {
    int k = p.size();
    if (k == 0) return -1;
    auto same = [&](int i, int j) { return p[i].size == p[j].size && p[i].up == p[j].up; };
    if (k == 3 && same(0, 1) && same(1, 2)) {           // три одинаковые: ищем непохожую на две другие
        auto eq = [&](int i, int j) { return p[i].odd == p[j].odd && p[i].top == p[j].top; };
        for (int i = 0; i < 3; i++) {
            int a = (i + 1) % 3, b = (i + 2) % 3;
            if (eq(a, b) && !eq(i, a)) return i;
        }
        return -1;
    }
    bool star = centerLamp;                             // чётность центра и его соседей
    for (const Part& q : p) star ^= q.top;
    for (int i = 0; i + 1 < k; i++)
        if (same(i, i + 1)) {                           // две одинаковые части
            if (p[i].odd != p[i + 1].odd) return p[i].odd != star ? i : i + 1;
            int other = (k == 3) ? 3 - i - (i + 1) : -1;
            return star == p[i].odd ? other : -1;
        }
    bool hi = false, lo = star;                         // все части разные
    for (const Part& q : p) hi ^= q.odd;
    if (k > 1) lo ^= p[1].odd;
    if (!hi) return lo ? 0 : -1;
    if (!lo) return k > 1 ? 1 : -1;
    return k > 2 ? 2 : 0;
}

void build(int n, const vector<pair<int, int>>& edges, const vector<bool>& a) {
    for (int i = 0; i < n; i++) adj[i].clear(), cut_[i] = false, lamp[i] = a[i];
    for (auto [u, v] : edges) adj[u].push_back(v), adj[v].push_back(u);
}

int SecondRun(int n, vector<pair<int, int>> edges, vector<bool> c) {
    build(n, edges, c);
    int start = 0;
    vector<Part> parts;
    for (bool first = true;; first = false) {
        int center = findCenter(start, first, parts);
        int go = choose(parts, lamp[center]);
        if (go == -1) return center;
        cut_[center] = true;
        start = parts[go].v;
    }
}

vector<bool> FirstRun(int n, vector<pair<int, int>> edges, vector<bool> a, int s) {
    build(n, edges, a);
    vector<Part> parts;
    vector<int> starts, centers;
    for (int start = 0;;) {                             // путь по центрам до s
        int c = findCenter(start, starts.empty(), parts);
        starts.push_back(start);
        centers.push_back(c);
        if (c == s) break;
        cut_[c] = true;
        int v = s;                                      // поднимаемся от s до центра
        while (v != -1 && par_[v] != c) v = par_[v];
        start = (v != -1) ? v : par_[c];
    }
    int target = -1;                                    // куда надо идти на этом уровне
    for (int i = (int)centers.size() - 1; i >= 0; i--) { // исправляем снизу вверх
        int c = centers[i];
        cut_[c] = false;
        findCenter(starts[i], i == 0, parts);
        int want = -1;
        for (int j = 0; j < (int)parts.size(); j++)
            if (parts[j].v == target) want = j;
        // лампочки, которые можно менять: центр и по две в чужих частях
        vector<pair<int, int>> cand = {{c, -1}};
        for (int j = 0; j < (int)parts.size(); j++) {
            int v = parts[j].v;
            if (j != want || parts[j].size == 1) cand.push_back({v, j});
            if (j != want)
                for (int u : adj[v])
                    if (u != c && !cut_[u]) {
                        cand.push_back({u, j});
                        break;
                    }
        }
        int best = -1;
        for (int mask = 0; mask < (1 << cand.size()); mask++) {
            if (best != -1 && __builtin_popcount(mask) >= __builtin_popcount(best)) continue;
            vector<Part> p = parts;
            bool centerLamp = lamp[c];
            for (int b = 0; b < (int)cand.size(); b++)
                if (mask >> b & 1) {
                    auto [v, j] = cand[b];
                    if (j == -1) centerLamp = !centerLamp;
                    else {
                        p[j].odd = !p[j].odd;
                        if (v == p[j].v) p[j].top = !p[j].top;
                    }
                }
            if (choose(p, centerLamp) == want) best = mask;
        }
        for (int b = 0; b < (int)cand.size(); b++)
            if (best >> b & 1) lamp[cand[b].first] = !lamp[cand[b].first];
        target = starts[i];
    }
    return vector<bool>(lamp, lamp + n);
}
