#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// сумма min(x + p, w - x + r) по всем целым x от 0 до w
ll house(ll p, ll r, ll w) {
    ll c = (w + r - p) / 2;                     // до c расстояние растёт, потом убывает
    return (c + 1) * p + c * (c + 1) / 2 + (w - c) * r + (w - c) * (w - c - 1) / 2;
}

int main() {
    int n, m, q;
    scanf("%d %d %d", &n, &m, &q);
    vector<vector<pair<int, int>>> g(n);
    vector<array<int, 3>> road(m);
    for (auto& [u, v, w] : road) {
        scanf("%d %d %d", &u, &v, &w), u--, v--;
        g[u].push_back({v, w}), g[v].push_back({u, w});
    }

    vector<vector<ll>> dist(n, vector<ll>(n, LLONG_MAX));
    vector<vector<int>> order(n);               // города от самого дальнего к самому близкому
    for (int s = 0; s < n; s++) {
        priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> heap;
        dist[s][s] = 0, heap.push({0, s});
        while (!heap.empty()) {
            auto [d, v] = heap.top();
            heap.pop();
            if (d > dist[s][v]) continue;
            order[s].push_back(v);
            for (auto [to, w] : g[v])
                if (d + w < dist[s][to]) dist[s][to] = d + w, heap.push({d + w, to});
        }
        reverse(order[s].begin(), order[s].end());
    }

    vector<char> want(n, 0);
    while (q--) {
        int t, x, k;
        scanf("%d %d", &t, &x), x--;
        if (t == 1) {
            want[x] ^= 1;
            continue;
        }
        scanf("%d", &k);
        auto [u, v, w] = road[x];
        ll ans = 0, top[10];                    // k самых больших расстояний до v среди пройденных городов
        fill(top, top + k, -1);
        for (int c : order[u]) {
            if (!want[c]) continue;
            ll p = dist[u][c], r = dist[v][c], old = top[k - 1];
            for (int i = 0; i < k; i++)
                if (r > top[i]) swap(r, top[i]);
            if (top[k - 1] == old) continue;
            ans += house(p, top[k - 1], w);             // новый домик
            if (old >= 0) ans -= house(p, old, w);      // его общая часть с прошлым
        }
        printf("%lld\n", ans);
    }
}
