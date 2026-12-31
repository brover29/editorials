#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int n, m, k;
    scanf("%d %d %d", &n, &m, &k);
    vector<int> w(n + m), who(n + m, 0);        // вес арбуза и друг, которому его отдали
    for (int& x : w) scanf("%d", &x);
    ll sum = accumulate(w.begin(), w.begin() + n, 0LL);
    int mx = *max_element(w.begin(), w.begin() + n);

    vector<int> b(m);                           // арбузы Абду от лёгкого к тяжёлому
    iota(b.begin(), b.end(), n);
    sort(b.begin(), b.end(), [&](int x, int y) { return w[x] < w[y]; });
    vector<ll> pre(m + 1, 0);
    for (int i = 0; i < m; i++) pre[i + 1] = pre[i] + w[b[i]];

    // хватит ли cnt купленных подряд арбузов, если самый тяжёлый из них i-й
    auto ok = [&](int i, int cnt) {
        ll big = cnt ? max(mx, w[b[i - 1]]) : mx;
        return n + cnt >= k && 2 * big <= sum + pre[i] - pre[i - cnt];
    };
    int best = ok(0, 0) ? 0 : m + 1, last = 0;
    for (int i = 1; i <= m; i++) {
        int cnt = min(i, best - 1);             // интересны только ответы меньше лучшего
        if (cnt < 1 || !ok(i, cnt)) continue;
        while (cnt > 1 && ok(i, cnt - 1)) cnt--;
        best = cnt, last = i;
    }
    if (best > m) {
        puts("-1");
        return 0;
    }

    vector<int> all(n);                         // все арбузы, которые раздаём
    iota(all.begin(), all.end(), 0);
    all.insert(all.end(), b.begin() + last - best, b.begin() + last);
    swap(all[0], *max_element(all.begin(), all.end(), [&](int x, int y) { return w[x] < w[y]; }));
    who[all[0]] = 1;                            // самый тяжёлый — первому другу, и больше ему ничего
    int p = 1;
    for (int f = 4; f <= k; f++) who[all[p++]] = f;     // друзьям с четвёртого — по одному
    ll s2 = 0, s3 = 0;
    for (; p < (int)all.size(); p++) {          // остальное — второму или третьему, у кого сейчас меньше
        int x = all[p];
        if (s2 <= s3) who[x] = 2, s2 += w[x];
        else who[x] = 3, s3 += w[x];
    }

    printf("%d\n", best);
    for (int i = 0; i < n; i++) printf("%d ", who[i]);
    puts("");
    for (int i = n; i < n + m; i++) printf("%d ", who[i]);
    puts("");
}
