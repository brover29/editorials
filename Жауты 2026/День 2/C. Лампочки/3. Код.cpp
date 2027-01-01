#include <algorithm>
#include <utility>
#include <vector>
using namespace std;

const int NO = 200001;              // «такой части нет»: дом без дорог и без света
vector<int> g[200005];
bool lamp[200005];                  // горит ли лампочка
bool gone[200005];                  // дом уже отрезан
int par[200005], sz[200005];
int cen;                            // центр текущего куска
int A, B, C;                        // соседи центра: красная часть, синяя и третья
bool crow;                          // все три части одинаковые, и это самый верх
bool bigger;                        // частей две, и красная больше синей

// Найти центр куска, в который вошли через дом start, и выбрать флажки.
void find(int start, bool top) {
    vector<int> q = {start};
    par[start] = NO;
    for (int i = 0; i < (int)q.size(); i++) {
        sz[q[i]] = 1;
        for (int u : g[q[i]])
            if (u != par[q[i]] && !gone[u]) {
                par[u] = q[i];
                q.push_back(u);
            }
    }
    int all = q.size();
    for (int i = all - 1; i > 0; i--) sz[par[q[i]]] += sz[q[i]];
    for (int v : q)
        if (2 * sz[v] > all) cen = v;           // самый нижний такой дом и есть центр

    vector<pair<int, int>> p;                   // размер части и её ближний к центру дом
    for (int u : g[cen])
        if (!gone[u]) p.push_back({u == par[cen] ? all - sz[cen] : sz[u], u});
    while (p.size() < 3) p.push_back({0, NO});
    sort(p.rbegin(), p.rend());
    A = p[0].second;
    B = p[1].second;
    C = p[2].second;
    if (p[1].first == p[2].first) swap(A, C);   // флажки даём одинаковым частям
    bigger = C == NO && p[0].first > p[1].first;
    crow = top && p[0].first == p[2].first;
    if (!top && p[0].first == p[2].first) {     // третья та, откуда мы вошли
        if (A == par[cen]) swap(A, C);
        if (B == par[cen]) swap(B, C);
    }
}

// сколько лампочек горит в части, которая начинается с дома u
int lit(int u) {
    int res = 0;
    vector<pair<int, int>> q = {{u, cen}};
    for (int i = 0; i < (int)q.size(); i++) {
        int v = q[i].first, from = q[i].second;
        res += lamp[v];
        for (int w : g[v])
            if (w != from && !gone[w]) q.push_back({w, v});
    }
    return res;
}

// Прочитать подсказку: в какую часть идти. NO значит «остаёмся в центре».
int hint() {
    int a = lit(A), b = lit(B), c = lit(C);
    if (crow) {                                 // белая ворона
        if (a % 2 == b % 2 && b % 2 == c % 2) return NO;
        if (a % 2 == b % 2) return C;
        if (a % 2 == c % 2) return B;
        return A;
    }
    int red = a - lamp[A] + lamp[B] + lamp[cen];
    int blue = b - lamp[B] + lamp[A] + lamp[cen];
    if (red % 2 == 1 && blue % 2 == 1) return NO;
    if (red % 2 == 1) return A;
    if (blue % 2 == 1) return B;
    return bigger ? A : C;
}

// Поменять как можно меньше лампочек вне нужной части, чтобы подсказка вела в to.
void fix(int to) {
    if (hint() == to) return;
    vector<int> can = {cen};                    // кого можно менять
    for (int u : g[cen]) {
        if (gone[u]) continue;
        int deep = NO;                          // ещё дом той же части
        for (int w : g[u])
            if (w != cen && !gone[w]) deep = w;
        if (u != to || deep == NO) can.push_back(u);
        if (u != to && deep != NO) can.push_back(deep);
    }
    for (int x : can) {                         // обычно хватает одной
        lamp[x] = !lamp[x];
        if (hint() == to) return;
        lamp[x] = !lamp[x];
    }
    for (int x : can)                           // для белой вороны бывает нужно две
        for (int y : can) {
            lamp[x] = !lamp[x];
            lamp[y] = !lamp[y];
            if (hint() == to) return;
            lamp[x] = !lamp[x];
            lamp[y] = !lamp[y];
        }
}

void build(int n, vector<pair<int, int>>& edges, vector<bool>& a) {
    for (int i = 0; i < n; i++) {
        g[i].clear();
        gone[i] = false;
        lamp[i] = a[i];
    }
    for (auto& e : edges) {
        g[e.first].push_back(e.second);
        g[e.second].push_back(e.first);
    }
}

vector<bool> FirstRun(int n, vector<pair<int, int>> edges, vector<bool> a, int s) {
    build(n, edges, a);
    vector<int> start = {0}, center, go;        // для каждого уровня: вход, центр, куда идти
    while (true) {                              // спускаемся к секретному дому
        find(start.back(), start.size() == 1);
        int to = NO;
        if (s != cen) {
            to = s;                             // поднимаемся от s, пока не дойдём до центра
            while (to != NO && par[to] != cen) to = par[to];
            if (to == NO) to = par[cen];        // s в той части, откуда мы вошли
        }
        center.push_back(cen);
        go.push_back(to);
        if (to == NO) break;
        gone[cen] = true;
        start.push_back(to);
    }
    for (int i = (int)go.size() - 1; i >= 0; i--) { // пишем подсказки снизу вверх
        gone[center[i]] = false;
        find(start[i], i == 0);
        fix(go[i]);
    }
    return vector<bool>(lamp, lamp + n);
}

int SecondRun(int n, vector<pair<int, int>> edges, vector<bool> c) {
    build(n, edges, c);
    int start = 0;
    bool top = true;
    while (true) {
        find(start, top);
        int to = hint();
        if (to == NO) return cen;
        gone[cen] = true;
        start = to;
        top = false;
    }
}
