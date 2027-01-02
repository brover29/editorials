#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

int n, q;
long long a[100005];
long long high[17][100005];    // самое высокое дерево среди 2^k деревьев, которые кончаются на i
long long low[17][100005];     // самое маленькое a[j] + j среди них же

void build() {
    for (int i = 1; i <= n; i++) {
        high[0][i] = a[i];
        low[0][i] = a[i] + i;
    }
    for (int k = 1; k < 17; k++) {
        for (int i = 1 << k; i <= n; i++) {
            int mid = i - (1 << (k - 1));
            high[k][i] = max(high[k - 1][i], high[k - 1][mid]);
            low[k][i] = min(low[k - 1][i], low[k - 1][mid]);
        }
    }
}

// высота дерева x в минуту t, если расти только от соседа слева
long long grow(int x, long long t) {
    long long best = a[x], limit = a[x] + x;
    int p = x - 1;                      // следующее дерево
    for (int k = 16; k >= 0; k--) {
        if (p < (1 << k)) continue;
        long long h = max(best, high[k][p]);
        long long l = min(limit, low[k][p]);
        if (h < t - x + l) {            // встречи ещё нет
            best = h;
            limit = l;
            p -= 1 << k;
        }
    }
    if (p > 0) best = max(best, min(a[p], t - x + limit));
    return best;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> n >> q;
    for (int i = 1; i <= n; i++) cin >> a[i];
    vector<int> x(q);
    vector<long long> t(q), ans(q);
    for (int i = 0; i < q; i++) cin >> x[i] >> t[i];
    build();
    for (int i = 0; i < q; i++) ans[i] = grow(x[i], t[i]);
    reverse(a + 1, a + n + 1);           // теперь то же самое справа
    build();
    for (int i = 0; i < q; i++) ans[i] = max(ans[i], grow(n + 1 - x[i], t[i]));
    for (int i = 0; i < q; i++) cout << ans[i] << "\n";
}
