#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    scanf("%d", &t);
    while (t--) {
        int n;
        scanf("%d", &n);
        vector<int> cnt(2 * n + 2, 0);          // cnt[h + n] — сколько раз в списке число h
        for (int i = 0, x; i < 2 * n; i++) {
            scanf("%d", &x);
            cnt[x + n]++;
        }
        string s;
        // выше нуля: на каждой высоте топчемся, потом шагаем вверх
        int up = 0;
        while (cnt[up + n] > 0) {
            for (int k = cnt[up + n] / 2; k > 1; k--) s += "LR";
            s += 'L';
            up++;
        }
        s += string(up, 'R');                   // и спускаемся обратно к нулю
        // ниже нуля то же самое, только вниз
        int down = 0;
        while (down < n && cnt[-down - 1 + n] > 0) {
            for (int k = cnt[-down - 1 + n] / 2; k > 1; k--) s += "RL";
            s += 'R';
            down++;
        }
        s += string(down, 'L');
        puts(s.c_str());
    }
}
