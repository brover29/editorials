#include <bits/stdc++.h>
using namespace std;

const int N = 100005;
int n, sz[N], par[N], ans[N], cs[N], cp[N], up_[N], down_[N];
bool removed_[N];
struct Edge { int to, back; };          // back — номер обратного ребра в списке соседа
vector<Edge> g[N];
vector<int> pre[N], sub[N];             // sub[u][i] — размер ветки i, pre[u][i] — сумма веток до i
int cntBuf[2 * N];

int main() {
    scanf("%d", &n);
    for (int i = 0; i + 1 < n; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        g[u].push_back({v, (int)g[v].size()});
        g[v].push_back({u, (int)g[u].size() - 1});
    }
    // размеры веток во все стороны
    vector<int> order = {1};
    for (int i = 0; i < (int)order.size(); i++)
        for (Edge e : g[order[i]])
            if (e.to != par[order[i]]) par[e.to] = order[i], order.push_back(e.to);
    for (int i = n - 1; i >= 0; i--) sz[order[i]]++, sz[par[order[i]]] += sz[order[i]];
    for (int u = 1; u <= n; u++) {
        int s = 0;
        for (Edge e : g[u]) {
            int b = (e.to == par[u]) ? n - sz[u] : sz[e.to];
            pre[u].push_back(s);
            sub[u].push_back(b);
            s += b;
        }
    }
    int* cnt = cntBuf + N;
    vector<int> stackC = {1};
    while (!stackC.empty()) {
        // центроид
        vector<int> comp = {stackC.back()};
        stackC.pop_back();
        cp[comp[0]] = 0;
        for (int i = 0; i < (int)comp.size(); i++) {
            cs[comp[i]] = 1;
            for (Edge e : g[comp[i]])
                if (e.to != cp[comp[i]] && !removed_[e.to]) cp[e.to] = comp[i], comp.push_back(e.to);
        }
        int total = comp.size(), c = comp[0];
        for (int i = total - 1; i >= 0; i--) {
            int u = comp[i];
            if (2 * cs[u] >= total) { c = u; break; }
            cs[cp[u]] += cs[u];
        }
        // up_[r] — момент, когда обход из r приходит в c; down_[v] — момент входа в v при корне c
        struct Node { int v, from; };   // from — номер ребра к c-стороне в списке v
        vector<vector<int>> br(g[c].size());
        for (int i = 0; i < (int)g[c].size(); i++) {
            Edge e = g[c][i];
            if (removed_[e.to]) continue;
            vector<Node> q = {{e.to, e.back}};
            up_[e.to] = 2 + pre[e.to][e.back];
            down_[e.to] = 2 + pre[c][i];
            for (int h = 0; h < (int)q.size(); h++) {
                auto [v, f] = q[h];
                br[i].push_back(v);
                for (int j = 0; j < (int)g[v].size(); j++) {
                    if (j == f || removed_[g[v][j].to]) continue;
                    int w = g[v][j].to, b = g[v][j].back;
                    up_[w] = up_[v] + 1 + pre[w][b] - (j < f ? sub[v][j] : 0);
                    down_[w] = down_[v] + 1 + pre[v][j] - (f < j ? sub[v][f] : 0);
                    q.push_back({w, b});
                }
            }
        }
        // корень c
        ans[c] += (c == 1);
        for (auto& b : br) for (int v : b) ans[c] += (down_[v] == v);
        // ветка v раньше ветки r
        cnt[c]++;
        for (auto& b : br) {
            for (int r : b) ans[r] += cnt[up_[r]];
            for (int v : b) cnt[v - down_[v] + 1]++;
        }
        cnt[c]--;
        for (auto& b : br) for (int v : b) cnt[v - down_[v] + 1]--;
        // ветка v позже ветки r
        for (int i = (int)br.size() - 1; i >= 0; i--) {
            for (int r : br[i]) ans[r] += cnt[up_[r] - sub[c][i]];
            for (int v : br[i]) cnt[v - down_[v] + 1]++;
        }
        for (auto& b : br) for (int v : b) cnt[v - down_[v] + 1]--;
        removed_[c] = true;
        for (Edge e : g[c]) if (!removed_[e.to]) stackC.push_back(e.to);
    }
    // v = r: удачен только корень 1
    for (int r = 1; r <= n; r++) printf("%d ", ans[r]);
}
