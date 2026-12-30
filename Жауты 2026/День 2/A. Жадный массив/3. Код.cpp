#include <bits/stdc++.h>
using namespace std;

const int M = 100000;       // наибольшее значение элемента

// Строка s длины P + 1: s[S] = 1, если сумму S можно собрать из взятых чисел.
// Новое число x (не меньше прежних) подходит <=> x — период строки s.
// Уровень хранит наименьший период p и сумму P0, при которой он появился.
struct Level {
    int p;
    long long P0;
    bool jump;              // число p было больше всей прежней суммы
    int prev;
};
vector<Level> lev;

struct State { int top; long long P; };

// префикс [0..w] строки состояния — палиндром?
bool palindrome(State s, long long w) {
    while (w <= s.P) {
        if (w == s.P) return true;                      // вся строка — палиндром
        const Level& L = lev[s.top];
        if ((s.P - w) % L.p == 0) return true;
        if (w >= L.p) return false;
        s = {L.prev, L.P0};
    }
    return false;
}

bool add(State& s, int x) {
    if (x > s.P) {
        bool same = false;                              // x продолжает старый период?
        if (s.top != -1) {
            const Level& L = lev[s.top];
            same = L.jump && x % L.p == 0 && x <= s.P + L.p;
        }
        if (!same) {
            lev.push_back({x, s.P, true, s.top});
            s.top = lev.size() - 1;
        }
    } else if (x % lev[s.top].p != 0) {
        long long w = s.P - x;                          // [0..w] — палиндром?
        if (w >= lev[s.top].p || !palindrome(s, w)) return false;
        lev.push_back({x, s.P, false, s.top});
        s.top = lev.size() - 1;
    }
    s.P += x;
    return true;
}

int main() {
    int n, type;
    scanf("%d %d", &n, &type);
    vector<int> a(n);
    for (int& x : a) scanf("%d", &x);
    sort(a.begin(), a.end());

    vector<State> st = {{-1, 0}};                       // st[j] — состояние после j меньших чисел
    int bad = -1;
    for (int i = 0; i < n && bad == -1; i++) {
        State s = st.back();
        if (add(s, a[i])) st.push_back(s);
        else bad = i;
    }
    if (bad == -1) {
        puts("infinite");
        return 0;
    }
    puts("finite");
    if (type == 0) return 0;

    vector<int> val, cnt, g;                            // разные значения, количества, НОД суффикса
    for (int x : a) {
        if (val.empty() || val.back() != x) val.push_back(x), cnt.push_back(0);
        cnt.back()++;
    }
    int m = val.size();
    g.assign(m + 1, 0);
    for (int i = m - 1; i >= 0; i--) g[i] = __gcd(g[i + 1], val[i]);

    vector<int> ans;
    size_t base = lev.size();
    int k = 0, taken = 0;                               // val[0..k-1] <= t, всего taken чисел
    for (int t = 1; t < a[bad]; t++) {
        while (val[k] <= t) taken += cnt[k++];
        State s = st[taken];
        bool ok = add(s, t);
        for (int i = k; ok && i < m; i++) {
            if (s.P >= 2 * M) {                         // дальше годятся только кратные p
                ok = g[i] % lev[s.top].p == 0;
                break;
            }
            ok = add(s, val[i]);
            s.P += (long long)(cnt[i] - 1) * val[i];
        }
        if (ok) ans.push_back(t);
        lev.resize(base);
    }
    printf("%d\n", (int)ans.size());
    for (int t : ans) printf("%d ", t);
    puts("");
}
