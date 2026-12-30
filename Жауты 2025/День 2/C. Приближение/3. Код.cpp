#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int n, q, S = 1;                        // S — размер дерева отрезков, степень двойки
vector<ll> x, y;

ll cross(int a, int b, int c) {         // > 0, если c слева от направления a -> b
    return (x[b] - x[a]) * (y[c] - y[a]) - (y[b] - y[a]) * (x[c] - x[a]);
}

struct Query { int l, r, id; ll dx, dy; };

int main() {
    scanf("%d %d", &n, &q);
    x.resize(n), y.resize(n);
    for (int i = 0; i < n; i++) scanf("%lld %lld", &x[i], &y[i]);
    while (S < n) S *= 2;

    // добавляем точки слева направо сразу во все вершины дерева, где они лежат
    vector<int> order(n);
    iota(order.begin(), order.end(), 0);
    sort(order.begin(), order.end(), [](int a, int b) { return make_pair(x[a], y[a]) < make_pair(x[b], y[b]); });
    vector<vector<int>> up(2 * S), down(2 * S);         // верхняя и нижняя части оболочки
    vector<int> left(2 * S, -1), right(2 * S, -1);      // самая левая и самая правая точка
    for (int p : order)
        for (int t = p + S; t >= 1; t /= 2) {
            if (left[t] == -1) left[t] = p;
            right[t] = p;
            auto& u = up[t];
            while (u.size() >= 2 && cross(u[u.size() - 2], u.back(), p) >= 0) u.pop_back();
            u.push_back(p);
            auto& d = down[t];
            while (d.size() >= 2 && cross(d[d.size() - 2], d.back(), p) <= 0) d.pop_back();
            d.push_back(p);
        }
    for (auto& d : down) reverse(d.begin(), d.end());

    // вершины дерева, из которых складывается отрезок [l, r]
    auto parts = [&](int l, int r, auto visit) {
        for (l += S, r += S + 1; l < r; l /= 2, r /= 2) {
            if (l & 1) visit(l++);
            if (r & 1) visit(--r);
        }
    };

    vector<ll> ans(q, 0);
    vector<Query> qs;
    for (int i = 0, l, r; i < q; i++) {
        scanf("%d %d", &l, &r);
        l--, r--;
        int a = l, b = l;               // самая левая и самая правая точка запроса
        parts(l, r, [&](int t) {
            if (x[left[t]] < x[a]) a = left[t];
            if (x[right[t]] > x[b]) b = right[t];
        });
        if (x[a] < x[b]) qs.push_back({l, r, i, x[b] - x[a], y[b] - y[a]});
    }
    // по возрастанию наклона прямой: самая дальняя точка сдвигается только в одну сторону
    sort(qs.begin(), qs.end(), [](const Query& a, const Query& b) { return a.dy * b.dx < b.dy * a.dx; });
    for (const Query& z : qs) {
        ll hi = LLONG_MIN, lo = LLONG_MAX;
        auto f = [&](int p) { return z.dx * y[p] - z.dy * x[p]; };
        parts(z.l, z.r, [&](int t) {
            auto& u = up[t];
            while (u.size() >= 2 && f(u[u.size() - 2]) >= f(u.back())) u.pop_back();
            hi = max(hi, f(u.back()));
            auto& d = down[t];
            while (d.size() >= 2 && f(d[d.size() - 2]) <= f(d.back())) d.pop_back();
            lo = min(lo, f(d.back()));
        });
        ans[z.id] = hi - lo;            // удвоенная площадь четырёхугольника
    }
    for (ll a : ans) printf("%lld\n", a);
}
