#include <bits/stdc++.h>
using namespace std;

long long c[3];                          // сколько исходов каждого вида
int v[3];                                // куда они ведут: 1 и 2 это лунки, 0 это старт

void change(int i, int j) {
    swap(c[i], c[j]);
    swap(v[i], v[j]);
}

void solve() {
    long long a, b, all = 1;
    cin >> a >> b;
    while (all < a + b) all *= 2;
    c[0] = a, v[0] = 1;
    c[1] = b, v[1] = 2;
    c[2] = all - a - b, v[2] = 0;
    vector<int> x, y;                    // две дороги из каждой новой вершины
    while (all > 1) {
        if (c[0] % 2 == 0) change(0, 2);
        if (c[1] % 2 == 0) change(1, 2);         // нечётные кучки впереди
        if (c[0] > c[1]) change(0, 1);           // первая не больше второй
        if (c[0] % 2 == 1) {
            x.push_back(v[0]);
            y.push_back(v[1]);
            c[1] -= c[0];
            v[0] = x.size() + 2;         // пары стали новой вершиной
        } else {
            c[0] /= 2;
        }
        c[1] /= 2;
        c[2] /= 2;
        all /= 2;
    }
    int s = 0;
    for (int i = 0; i < 3; i++)
        if (c[i] == 1) s = v[i];         // остался один исход, это старт
    cout << x.size() + 2 << " " << s << "\n";
    for (int i = 0; i < (int)x.size(); i++) {
        if (x[i] == 0) x[i] = s;
        if (y[i] == 0) y[i] = s;
        cout << x[i] << " " << y[i] << "\n";
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int t, n;
    cin >> t >> n;
    while (t--) solve();
}
