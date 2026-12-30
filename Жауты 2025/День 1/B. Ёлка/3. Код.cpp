#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const int K = 4;                        // столько лучших детей хватает

// Лучшие дети: (длина каркаса, номер ребёнка), дети разные, длины по убыванию.
struct Best {
    vector<pair<ll, int>> a;
    void add(ll len, int child) {
        for (size_t i = 0; i < a.size(); i++)
            if (a[i].second == child) {
                if (a[i].first >= len) return;
                a.erase(a.begin() + i);
                break;
            }
        size_t i = 0;
        while (i < a.size() && a[i].first >= len) i++;
        a.insert(a.begin() + i, {len, child});
        if (a.size() > K) a.pop_back();
    }
};

struct Item { int d; ll len; int child; };              // ветки длины d в вершине child

int n;
vector<pair<int, int>> g[200005];                       // (сосед, длина ребра)
vector<pair<int, ll>> down_[200005], up_[200005];       // (длина веток d, длина каркаса)
int par[200005], pw[200005];                            // предок и длина ребра к нему

int main() {
    scanf("%d", &n);
    for (int i = 1; i < n; i++) {
        int u, v, w;
        scanf("%d %d %d", &u, &v, &w);
        g[u].push_back({v, w});
        g[v].push_back({u, w});
    }
    vector<int> order = {1};                            // сначала предки, потом дети
    for (int i = 0; i < (int)order.size(); i++)
        for (auto [to, w] : g[order[i]])
            if (to != par[order[i]]) par[to] = order[i], pw[to] = w, order.push_back(to);

    ll ans = 0;
    for (int i = n - 1; i >= 0; i--) {
        int v = order[i];
        vector<int> len;                                // длины рёбер к детям
        vector<Item> lo, hi;
        for (auto [to, w] : g[v]) {
            if (to == par[v]) continue;
            len.push_back(w);
            for (auto [d, l] : down_[to]) lo.push_back({d, l + w, to});
            for (auto [d, l] : up_[to]) hi.push_back({d, l + w, to});
            vector<pair<int, ll>>().swap(down_[to]);
            vector<pair<int, ll>>().swap(up_[to]);
        }
        sort(len.begin(), len.end());
        sort(lo.begin(), lo.end(), [](const Item& a, const Item& b) { return a.d < b.d; });
        sort(hi.begin(), hi.end(), [](const Item& a, const Item& b) { return a.d > b.d; });

        vector<array<int, 3>> cand;                     // (d, рёбер вниз, рёбер всего)
        for (int l = 0, r; l < (int)len.size(); l = r) {
            for (r = l; r < (int)len.size() && len[r] == len[l]; r++) {}
            int all = r - l + (pw[v] == len[l]);
            if (all >= 2) cand.push_back({len[l], r - l, all});
        }

        down_[v].push_back({0, 0});                     // каркас заканчивается в v
        vector<Best> left(cand.size());
        Best best;
        size_t p = 0;
        for (size_t j = 0; j < cand.size(); j++) {      // d растёт, снизу ветки короче d
            auto [d, cnt, all] = cand[j];
            for (; p < lo.size() && lo[p].d < d; p++) best.add(lo[p].len, lo[p].child);
            left[j] = best;
            for (auto [l, to] : best.a)
                if (cnt - (pw[to] == d) >= 2) {
                    down_[v].push_back({d, l});
                    break;
                }
            for (auto [l, to] : best.a)
                if (all - (pw[to] == d) >= 2) ans = max(ans, l);
        }
        best = Best();
        p = 0;
        for (int j = (int)cand.size() - 1; j >= 0; j--) { // d убывает, снизу ветки длиннее d
            auto [d, cnt, all] = cand[j];
            for (; p < hi.size() && hi[p].d > d; p++) best.add(hi[p].len, hi[p].child);
            if (cnt >= 2) {
                ll l = 0;                               // каркас начинается в v
                for (auto [x, to] : best.a)
                    if (cnt - (pw[to] == d) >= 2) l = max(l, x);
                up_[v].push_back({d, l});
            }
            for (auto [x, a] : best.a)                  // склеиваем две половины в v
                for (auto [y, b] : left[j].a)
                    if (a != b && all - (pw[a] == d) - (pw[b] == d) >= 2) ans = max(ans, x + y);
        }
        for (const Item& q : hi) ans = max(ans, q.len); // каркас приходит в v и заканчивается
    }
    printf("%lld\n", ans);
}
