#include <bits/stdc++.h>
using namespace std;

int n, m, ans;
int sum[2505][2505];                     // сумма чисел в верхнем левом углу таблицы
int up[2505];                            // высота столбика: свободные клетки подряд вверх
int h[2505], l[2505], best[2505];        // стек ступеней: высота, левый край, лучшее на ней

int rect(int a, int b, int c, int d) {   // строки a..b, столбцы c..d
    return sum[b][d] - sum[a - 1][d] - sum[b][c - 1] + sum[a - 1][c - 1];
}

void solve(int i) {                      // холм стоит на строке i
    int top = 0;                         // h[0] = 0, в best[0] соберётся ответ
    best[0] = 0;
    for (int j = 1; j <= m + 1; j++) {   // up[m + 1] = 0 закроет все ступени
        while (h[top] > up[j]) {
            int low = max(up[j], h[top - 1]);
            int cost = best[top] + rect(i - h[top] + 1, i - low, l[top], j - 1);
            if (h[top - 1] >= up[j]) {
                top--;                   // ступень закончилась
                best[top] = max(best[top], cost);
            } else {
                h[top] = up[j];          // закончился только верх ступени
                best[top] = cost;
            }
        }
        if (h[top] < up[j]) {
            top++;
            h[top] = up[j];
            l[top] = j;
            best[top] = 0;
        }
    }
    ans = max(ans, best[0]);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        string s;
        cin >> s;
        for (int j = 1; j <= m; j++) {
            int x = 0;
            if (s[j - 1] == 'X') {
                up[j] = 0;
            } else {
                up[j]++;
                x = s[j - 1] - '0';
            }
            sum[i][j] = x + sum[i - 1][j] + sum[i][j - 1] - sum[i - 1][j - 1];
        }
        solve(i);
    }
    cout << ans << "\n";
}
