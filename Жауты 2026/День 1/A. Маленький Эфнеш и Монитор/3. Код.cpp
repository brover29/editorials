#include <bits/stdc++.h>
using namespace std;

const int B = 17, FULL = (1 << B) - 1;
// need[t][S][b] — кнопка типа t, которая меняет бит b и только биты из S (0 — такой нет)
int need[2][1 << B][B];

int main() {
    int n, q;
    scanf("%d %d", &n, &q);
    vector<int> type(n + 1), v(n + 1), mask(n + 1);
    for (int i = 1; i <= n; i++) {
        char s[4];
        scanf("%3s %d", s, &v[i]);
        type[i] = (s[0] == 'o');                        // 0 — and, 1 — or
        mask[i] = type[i] ? v[i] : FULL ^ v[i];         // трафарет кнопки
        for (int b = 0; b < B; b++)
            if (mask[i] >> b & 1) need[type[i]][mask[i]][b] = i;
    }
    for (int t = 0; t < 2; t++)                         // SOS: собираем по подмаскам
        for (int j = 0; j < B; j++)
            for (int S = 0; S <= FULL; S++)
                if (S >> j & 1)
                    for (int b = 0; b < B; b++)
                        if (!need[t][S][b]) need[t][S][b] = need[t][S ^ (1 << j)][b];
    while (q--) {
        int x, y;
        scanf("%d %d", &x, &y);
        int F = 0;                                      // свободные биты
        vector<int> ops;                                // нажатия с конца
        bool found = true;
        while (found) {
            found = false;
            for (int b = 0; b < B; b++) {
                if (F >> b & 1) continue;
                int t = y >> b & 1;                     // 0 ставит and, 1 ставит or
                int id = need[t][F | (t ? y : FULL ^ y)][b];
                if (id) {
                    ops.push_back(id);
                    F |= mask[id];
                    found = true;
                }
            }
        }
        if ((x ^ y) & ~F) {
            puts("-1");
            continue;
        }
        printf("%d\n", (int)ops.size());
        for (int i = (int)ops.size() - 1; i >= 0; i--)
            printf("%s %d\n", type[ops[i]] ? "or" : "and", v[ops[i]]);
    }
}
