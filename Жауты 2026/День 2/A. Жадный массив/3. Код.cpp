#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

// Клетка S полоски закрашена, если сумму S можно собрать из взятых чисел.
// Сами клетки не храним. Про полоску помним сумму P и номер k последней записи истории.
// Запись: период per появился, когда сумма полоски была sum, а до неё шла запись prv.
int per[105], prv[105];
long long sum[105];
bool jump[105];                  // это число было больше всей прежней суммы
int cnt = 0;                        // сколько записей, нумеруем с единицы

// палиндром ли начало полоски, клетки от 0 до w
bool palindrome(int k, long long P, long long w) {
    while (w <= P) {
        if (w == P) return true;                // вся полоска симметрична
        if ((P - w) % per[k] == 0) return true; // сдвиг кратен периоду
        if (w >= per[k]) return false;          // кусок длиннее периода
        P = sum[k];                             // берём полоску постарше
        k = prv[k];
    }
    return false;                               // кончился на пустой клетке
}

// добавить x, не меньшее всех взятых; false, если жадность ломается
bool add(int& k, long long& P, int x) {
    bool change;                                // меняется ли период
    if (x <= P) {
        if (!palindrome(k, P, P - x)) return false;
        change = x % per[k] != 0;
    } else {                                    // x за концом полоски
        change = k == 0 || !jump[k] || x % per[k] != 0 || x > P + per[k];
    }
    if (change) {
        cnt++;
        per[cnt] = x;
        sum[cnt] = P;
        prv[cnt] = k;
        jump[cnt] = x > P;
        k = cnt;
    }
    P += x;
    return true;
}

int n, type;
int a[100005];
int kk[100005];                     // состояние после i меньших чисел: последняя запись
long long pp[100005];               // и сумма
int g[100005];                      // НОД чисел с i-го до последнего

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> n >> type;
    for (int i = 1; i <= n; i++) cin >> a[i];
    sort(a + 1, a + n + 1);

    int bad = 0;                    // первое число, на котором жадность ломается
    for (int i = 1; i <= n && bad == 0; i++) {
        kk[i] = kk[i - 1];
        pp[i] = pp[i - 1];
        if (!add(kk[i], pp[i], a[i])) bad = i;
    }
    if (bad == 0) {
        cout << "infinite\n";
        return 0;
    }
    cout << "finite\n";
    if (type == 0) return 0;

    for (int i = n; i >= 1; i--) g[i] = __gcd(g[i + 1], a[i]);
    vector<int> ans;
    int start = cnt, j = 0;                     // j чисел не больше t
    for (int t = 1; t < a[bad]; t++) {
        while (a[j + 1] <= t) j++;
        int k = kk[j];
        long long P = pp[j];
        bool ok = add(k, P, t);
        for (int i = j + 1; i <= n && ok; i++) {
            if (P >= 200000) {                  // дальше только кратные периоду
                ok = g[i] % per[k] == 0;
                break;
            }
            ok = add(k, P, a[i]);
        }
        if (ok) ans.push_back(t);
        cnt = start;                            // забываем записи этого t
    }
    cout << ans.size() << "\n";
    for (int t : ans) cout << t << " ";
    cout << "\n";
}
