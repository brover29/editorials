#include <algorithm>
#include <array>
#include <iostream>
#include <vector>
using namespace std;

const int K = 400;
int n, m, q;
int a[80005], b[80005], from[80005], to[80005];   // дорога a-b, годы from..to
vector<int> t;                                    // годы, с которых что-то меняется
int up[80005], sz[80005], big[80005];             // главный город, размер куска
int num[80005], same[K + 1][K + 1];
vector<int> joined;                               // кого подвесили, по порядку

using Ask = array<int, 4>;                        // вопрос: города x, y и годы l..r

int root(int v) {
    while (up[v] != v) v = up[v];
    return v;
}

void unite(int x, int y) {
    x = root(x);
    y = root(y);
    if (x == y) return;
    if (sz[x] > sz[y]) swap(x, y);
    up[x] = y;
    sz[y] += sz[x];
    joined.push_back(x);
}

void undo(int was) {                              // отцепить всё, что подвесили позже
    while ((int)joined.size() > was) {
        int x = joined.back();
        joined.pop_back();
        sz[up[x]] -= sz[x];
        up[x] = x;
    }
}

void wake(int v, vector<int>& live) {             // у города есть меняющаяся дорога
    if (num[v]) return;
    live.push_back(v);
    num[v] = live.size();
}

// для каждого вопроса: в скольких из его лет, попавших в отрезок, города связаны
vector<int> solve(int lo, int hi, vector<int>& roads, vector<Ask>& asks) {
    int first = t[lo], last = t[hi] - 1, was = joined.size();
    vector<int> rest, live;
    for (int e : roads) {
        if (to[e] < first || from[e] > last) continue;            // здесь нет
        if (from[e] <= first && last <= to[e]) unite(a[e], b[e]); // весь отрезок
        else rest.push_back(e);                                   // меняющаяся
    }
    for (int e : rest) {
        wake(root(a[e]), live);
        wake(root(b[e]), live);
    }
    int now = joined.size();
    for (int e : rest) unite(a[e], b[e]);  // открыли все разом
    for (int v : live) big[v] = root(v);
    undo(now);

    vector<int> ans(asks.size()), id(asks.size(), -1);
    vector<Ask> next;                             // разные вопросы, на которые нет ответа
    next.reserve(asks.size());
    for (int i = 0; i < (int)asks.size(); i++) {
        int x = root(asks[i][0]), y = root(asks[i][1]);
        int l = max(asks[i][2], first), r = min(asks[i][3], last);
        if (l > r) continue;
        if (x == y) ans[i] = r - l + 1;           // связаны все эти годы
        if (x == y || big[x] != big[y]) continue; // не связаны ни в один год
        if (num[x] > num[y]) swap(x, y);
        bool full = l == first && r == last && live.size() <= K;
        if (full && same[num[x]][num[y]]) {       // такой вопрос уже есть
            id[i] = same[num[x]][num[y]] - 1;
            continue;
        }
        id[i] = next.size();
        next.push_back({x, y, l, r});
        if (full) same[num[x]][num[y]] = next.size();
    }
    if (live.size() <= K)
        for (auto& p : next) same[num[p[0]]][num[p[1]]] = 0;
    for (int v : live) {
        num[v] = 0;
        big[v] = v;
    }

    if (!next.empty()) {
        int mid = (lo + hi) / 2;
        vector<int> left = solve(lo, mid, rest, next);
        vector<int> right = solve(mid, hi, rest, next);
        for (int i = 0; i < (int)asks.size(); i++)
            if (id[i] >= 0) ans[i] = left[id[i]] + right[id[i]];
    }
    undo(was);
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> n >> m;
    vector<int> roads;
    t.push_back(1);
    t.push_back(1000000001);
    for (int i = 0; i < m; i++) {
        cin >> a[i] >> b[i] >> from[i] >> to[i];
        t.push_back(from[i]);
        t.push_back(to[i] + 1);
        roads.push_back(i);
    }
    sort(t.begin(), t.end());
    for (int v = 1; v <= n; v++) {
        up[v] = big[v] = v;
        sz[v] = 1;
    }
    cin >> q;
    vector<Ask> asks(q);
    for (int i = 0; i < q; i++)
        for (int j = 0; j < 4; j++) cin >> asks[i][j];
    vector<int> ans = solve(0, t.size() - 1, roads, asks);
    for (int x : ans) cout << x << "\n";
}
