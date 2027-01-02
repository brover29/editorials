#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

int n, q;
int a[300005], b[300005];      // 1: улица ведёт на восток (a) или на юг (b)
int fa[300005], fb[300005];    // деревья Фенвика: сколько таких улиц

void add(int* f, int i, int x) {
    for (; i <= n; i += i & -i) f[i] += x;
}

int sum(int* f, int i) {
    int s = 0;
    for (; i > 0; i -= i & -i) s += f[i];
    return s;
}

// зона: улицы от l до r. Оставляем по одной каждого вида
void zone(vector<int>& v, int* f, int l, int r) {
    int ones = sum(f, r) - sum(f, l - 1);
    if (ones > 0) v.push_back(1);
    if (ones < r - l + 1) v.push_back(0);
}

// направления оставленных улиц; x и y превращаются в номера в этом списке
vector<int> pick(int* d, int* f, int& x, int& y) {
    int l = min(x, y), r = max(x, y);
    bool swapped = x > y;
    vector<int> v;
    zone(v, f, 1, l - 1);
    x = v.size();
    v.push_back(d[l]);
    if (l < r) {
        zone(v, f, l + 1, r - 1);
        v.push_back(d[r]);
    }
    y = (int)v.size() - 1;
    zone(v, f, r + 1, n);
    if (swapped) swap(x, y);
    return v;
}

vector<int> r, c;
bool seen[8][8];

// обход маленькой карты, не больше 8 на 8
void dfs(int i, int j) {
    int h = r.size(), w = c.size();
    if (i < 0 || j < 0 || i == h || j == w || seen[i][j]) return;
    seen[i][j] = true;
    dfs(i, r[i] ? j + 1 : j - 1);    // по горизонтальной улице
    dfs(c[j] ? i + 1 : i - 1, j);    // по вертикальной улице
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int t;
    cin >> t;
    while (t--) {
        string s, z;
        cin >> n >> q >> s >> z;
        fill(fa, fa + n + 1, 0);
        fill(fb, fb + n + 1, 0);
        for (int i = 1; i <= n; i++) {
            a[i] = (s[i - 1] == 'R');
            b[i] = (z[i - 1] == 'D');
            add(fa, i, a[i]);
            add(fb, i, b[i]);
        }
        while (q--) {
            int type, r1, c1, r2, c2;
            cin >> type >> r1;
            if (type == 2) {
                add(fa, r1, 1 - 2 * a[r1]);
                a[r1] = 1 - a[r1];
            } else if (type == 3) {
                add(fb, r1, 1 - 2 * b[r1]);
                b[r1] = 1 - b[r1];
            } else {
                cin >> c1 >> r2 >> c2;
                r = pick(a, fa, r1, r2);
                c = pick(b, fb, c1, c2);
                fill(&seen[0][0], &seen[0][0] + 64, false);
                dfs(r1, c1);
                cout << (seen[r2][c2] ? "YES\n" : "NO\n");
            }
        }
    }
}
