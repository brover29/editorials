#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int t;
    scanf("%d", &t);
    while (t--) {
        int n, d;
        scanf("%d %d", &n, &d);
        vector<ll> a(n + 1), b(n + 1, 0);
        for (int i = 1; i <= n; i++) scanf("%lld", &a[i]);
        for (int i = 1; i <= n; i++) {
            scanf("%lld", &b[i]);
            b[i] += b[i - 1];                   // сколько задач пришло за первые i дней
        }
        // best[j] — больше всего задач, если работать j дней; j идёт от days
        // lo = best[days], а steps — на сколько прибавляет каждый следующий рабочий день
        multiset<ll> steps;
        ll lo = 0, hi = 0;                      // hi — самое большое из best
        int days = 0;
        bool ok = true;
        for (int i = 1; i <= n && ok; i++) {
            steps.insert(a[i]);                 // новый день: ступенька высоты a[i]
            hi += a[i];
            while (hi > b[i]) {                 // потолок: больше, чем пришло, не сделать
                ll s = *steps.begin(), cut = min(s, hi - b[i]);
                steps.erase(steps.begin());
                if (s > cut) steps.insert(s - cut);
                hi -= cut;
            }
            ll need = i == n ? b[n] : b[max(0, i - d + 1)];
            while (lo < need && ok) {           // пол: эти задачи уже должны быть готовы
                if (steps.empty()) {
                    ok = false;
                } else {
                    lo += *steps.rbegin();      // без ещё одного рабочего дня не обойтись
                    steps.erase(prev(steps.end()));
                    days++;
                }
            }
        }
        printf("%d\n", ok ? days : -1);
    }
}
