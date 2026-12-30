#include <bits/stdc++.h>
using namespace std;

const int S = 320;                      // полос в строках (и в столбцах) не больше 2 * 160

int n, m, r, c;
int a[160][160];
vector<pair<int, int>> layer[S];        // клетки на расстоянии d от фокуса
bitset<S> adj[S], unseen;               // adj[u] — столбцы, с которыми строку u связывают лишние клетки
int owner[S];                           // какая строка взяла этот столбец, -1 — никакая

bool augment(int u) {                   // алгоритм Куна на битовых масках
    while (true) {
        int v = (adj[u] & unseen)._Find_first();
        if (v == S) return false;
        unseen[v] = 0;
        if (owner[v] == -1 || augment(owner[v])) {
            owner[v] = u;
            return true;
        }
    }
}

int main() {
    scanf("%d %d %d %d", &n, &m, &r, &c);
    r--, c--;
    int k = 0;                          // количество слоёв
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) {
            scanf("%d", &a[i][j]);
            int d = abs(i - r) + abs(j - c);
            layer[d].push_back({i, j});
            k = max(k, d + 1);
        }
    vector<int> mn(k);                  // mn[d] — минимум на расстоянии не больше d
    for (int d = 0; d < k; d++) {
        mn[d] = d ? mn[d - 1] : INT_MAX;
        for (auto [i, j] : layer[d]) mn[d] = min(mn[d], a[i][j]);
    }

    vector<int> dp(k + 1, INT_MAX);     // dp[d] — ответ для первых d слоёв
    dp[0] = 0;
    for (int from = 0; from < k; from++) {
        for (int u = 0; u < S; u++) adj[u].reset(), owner[u] = -1;
        vector<char> used(S, 0);
        int cuts = 0;                   // размер паросочетания = сколько нужно срезов
        // зона слоёв < from делит строку или столбец на две полосы
        auto add = [&](int i, int j) {
            int row = 2 * i + (abs(i - r) < from && j > c);
            int col = 2 * j + (abs(j - c) < from && i > r);
            adj[row][col] = 1;
        };
        vector<pair<int, int>> equal;   // клетки, равные текущему минимуму
        for (int to = from; to < k; to++) {
            if (to > from && mn[to] < mn[to - 1]) {
                for (auto [i, j] : equal) add(i, j);
                equal.clear();
            }
            for (auto [i, j] : layer[to])
                if (a[i][j] > mn[to]) add(i, j);
                else equal.push_back({i, j});
            for (bool grown = true; grown;) {
                grown = false;
                unseen.set();
                for (int u = 0; u < 2 * n; u++)
                    if (!used[u] && augment(u)) used[u] = 1, cuts++, grown = true;
            }
            dp[to + 1] = min(dp[to + 1], dp[from] + cuts);
        }
    }
    printf("%d\n", dp[k]);
}
