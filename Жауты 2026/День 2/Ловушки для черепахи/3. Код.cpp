#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

struct Trap { int top, left, bottom, right; ll cost; };
int n, m, k;
vector<Trap> a;     // отсортированы по bottom
vector<int> mn;     // дерево отрезков: минимум left

void build(int v, int l, int r) {
    if (l == r) { mn[v] = a[l].left; return; }
    int mid = (l + r) / 2;
    build(2 * v, l, mid);
    build(2 * v + 1, mid + 1, r);
    mn[v] = min(mn[2 * v], mn[2 * v + 1]);
}

// достать все ловушки с номером >= from, у которых left <= lim
void extract(int v, int l, int r, int from, int lim, vector<int>& out) {
    if (r < from || mn[v] > lim) return;
    if (l == r) {
        out.push_back(l);
        mn[v] = INT_MAX;            // вычеркнули
        return;
    }
    int mid = (l + r) / 2;
    extract(2 * v, l, mid, from, lim, out);
    extract(2 * v + 1, mid + 1, r, from, lim, out);
    mn[v] = min(mn[2 * v], mn[2 * v + 1]);
}

int main() {
    scanf("%d %d %d", &n, &m, &k);
    a.resize(k);
    for (Trap& t : a) {
        int x, y, s; ll c;
        scanf("%d %d %d %lld", &x, &y, &s, &c);
        t = {x, y, x + s - 1, y + s - 1, c};
    }
    sort(a.begin(), a.end(), [](const Trap& p, const Trap& q) {
        return p.bottom < q.bottom;
    });
    mn.resize(4 * k);
    build(1, 0, k - 1);

    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> pq;
    // зона: bottom >= row и left <= col
    auto relax = [&](int row, int col, ll d) {
        int from = lower_bound(a.begin(), a.end(), row,
            [](const Trap& t, int r) { return t.bottom < r; }) - a.begin();
        vector<int> got;
        extract(1, 0, k - 1, from, col, got);
        for (int j : got) pq.push({d + a[j].cost, j});
    };
    relax(1, 1, 0);                 // касаются левого края
    relax(n, m, 0);                 // касаются нижнего края
    while (!pq.empty()) {
        auto [d, i] = pq.top(); pq.pop();
        if (a[i].top == 1 || a[i].right == m) {
            printf("%lld\n", d);    // верхний или правый край
            return 0;
        }
        relax(a[i].top - 1, a[i].right + 1, d);
    }
    puts("-1");
}
