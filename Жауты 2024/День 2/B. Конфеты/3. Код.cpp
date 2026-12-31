#include <bits/stdc++.h>
using namespace std;

int n, q;
vector<int> prv, nxt;           // где такая же конфета стоит в прошлый и в следующий раз

// сколько разных видов на каждом отрезке [l[i], r[i]]
vector<int> kinds(const vector<int>& l, const vector<int>& r) {
    vector<int> head(n, -1), link(q), res(q, 0), tree(n + 1, 0);
    for (int i = 0; i < q; i++)
        if (l[i] <= r[i]) link[i] = head[r[i]], head[r[i]] = i;
    auto add = [&](int i, int v) {
        for (i++; i <= n; i += i & -i) tree[i] += v;
    };
    int all = 0;
    for (int i = 0; i < n; i++) {               // отмечаем последнюю на сегодня конфету каждого вида
        add(i, 1);
        if (prv[i] >= 0) add(prv[i], -1);
        else all++;
        for (int j = head[i]; j >= 0; j = link[j]) {
            res[j] = all;
            for (int t = l[j]; t > 0; t -= t & -t) res[j] -= tree[t];
        }
    }
    return res;
}

int main() {
    scanf("%d %d", &n, &q);
    prv.assign(n, -1), nxt.assign(n, n);
    vector<int> pos(n + 1, -1);
    for (int i = 0; i < n; i++) {
        int a;
        scanf("%d", &a);
        if (pos[a] >= 0) prv[i] = pos[a], nxt[pos[a]] = i;
        pos[a] = i;
    }
    vector<int> l(q), r(q);
    for (int i = 0; i < q; i++) scanf("%d %d", &l[i], &r[i]), l[i]--, r[i]--;

    vector<int> D = kinds(l, r), ans(q, 0), A = l, B = r;
    // d — сколько видов от i до середины, cnt — на сколько полных кусков это делится, rest — где начинается остаток
    vector<int> d(n), cnt(n), rest(n);
    for (int h = 1; h < n; h *= 2) {
        for (int m = h; m < n; m += 2 * h) {    // середина между m - 1 и m
            for (int i = m - 1, e = m - 1, c = 0; i >= m - h; i--) {
                c += nxt[i] >= m;
                while (prv[e] >= i) e--;        // [i, e] — самый короткий полный кусок
                d[i] = c, cnt[i] = 1, rest[i] = e + 1;
                if (e + 1 < m && d[e + 1] == c) cnt[i] += cnt[e + 1], rest[i] = rest[e + 1];
            }
            for (int i = m, s = m, c = 0; i < min(n, m + h); i++) {
                c += prv[i] < m;
                while (nxt[s] <= i) s++;        // [s, i] — то же самое справа налево
                d[i] = c, cnt[i] = 1, rest[i] = s - 1;
                if (s - 1 >= m && d[s - 1] == c) cnt[i] += cnt[s - 1], rest[i] = rest[s - 1];
            }
        }
        for (int i = 0; i < q; i++) {
            int x = l[i] ^ r[i];
            if (x < h || x >= 2 * h) continue;  // середина этого запроса на другом уровне
            if (d[l[i]] == D[i]) ans[i] += cnt[l[i]], A[i] = rest[l[i]];
            if (d[r[i]] == D[i]) ans[i] += cnt[r[i]], B[i] = rest[r[i]];
        }
    }
    vector<int> M = kinds(A, B);                // остатки у середины: вдруг это ещё один полный кусок
    for (int i = 0; i < q; i++) printf("%d\n", ans[i] + (M[i] == D[i]));
}
