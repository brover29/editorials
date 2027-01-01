#include <algorithm>
#include <iostream>
#include <queue>
#include <vector>
using namespace std;

int n, m, q;
vector<pair<int, int>> g[1005];         // куда ведёт дорога и какой она длины
int from[1005], to[1005], len[1005];    // концы и длина каждой дороги
long long dist[1005][1005];
vector<int> order[1005];                // города от дальних к ближним
bool want[1005];                        // отмечен ли город

// Алгоритм Дейкстры: расстояния от города s до всех остальных.
void dijkstra(int s) {
    for (int v = 1; v <= n; v++) dist[s][v] = 1e18;
    priority_queue<pair<long long, int>> heap;      // расстояния с минусом: сверху самое маленькое
    dist[s][s] = 0;
    heap.push({0, s});
    while (!heap.empty()) {
        long long d = -heap.top().first;
        int v = heap.top().second;
        heap.pop();
        if (d > dist[s][v]) continue;
        order[s].push_back(v);          // города выходят от ближних к дальним
        for (pair<int, int> e : g[v]) {
            if (d + e.second < dist[s][e.first]) {
                dist[s][e.first] = d + e.second;
                heap.push({-dist[s][e.first], e.first});
            }
        }
    }
    reverse(order[s].begin(), order[s].end());
}

// a + (a + 1) + (a + 2) + ..., всего cnt чисел
long long up(long long a, long long cnt) {
    return cnt * (2 * a + cnt - 1) / 2;
}

// сколько клеток в домике со стенами p и r на дороге длины w
long long house(long long p, long long r, long long w) {
    long long c = (w + r - p) / 2;      // в точках от 0 до c столбики растут
    return up(p, c + 1) + up(r, w - c);
}

// сумма k-х расстояний по всем точкам дороги e
long long solve(int e, int k) {
    long long ans = 0, wall[11];
    fill(wall, wall + 11, -1);              // k самых высоких правых стен
    for (int x : order[from[e]]) {          // левая стена всё ниже и ниже
        if (!want[x]) continue;
        long long p = dist[from[e]][x];
        long long r = dist[to[e]][x];
        long long old = wall[k];
        for (int i = 1; i <= k; i++)        // ставим стену r на её место
            if (r > wall[i]) swap(r, wall[i]);
        if (wall[k] == old) continue;
        ans += house(p, wall[k], len[e]);
        if (old != -1) ans -= house(p, old, len[e]);
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> n >> m >> q;
    for (int i = 1; i <= m; i++) {
        cin >> from[i] >> to[i] >> len[i];
        g[from[i]].push_back({to[i], len[i]});
        g[to[i]].push_back({from[i], len[i]});
    }
    for (int s = 1; s <= n; s++) dijkstra(s);
    while (q--) {
        int type, x, k;
        cin >> type >> x;
        if (type == 1) {
            want[x] = !want[x];
        } else {
            cin >> k;
            cout << solve(x, k) << "\n";
        }
    }
}
