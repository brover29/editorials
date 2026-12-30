#include <bits/stdc++.h>
using namespace std;

int readInt() {
    int c = getchar_unlocked(), x = 0;
    while (c < '0') c = getchar_unlocked();
    for (; c >= '0'; c = getchar_unlocked()) x = x * 10 + c - '0';
    return x;
}

int main() {
    int n = readInt();
    vector<int> h(n);
    for (int& x : h) x = readInt();
    int top = *max_element(h.begin(), h.end());

    vector<int> gap(1, 0);              // сколько страусов до, между и после самых высоких
    for (int x : h)
        if (x == top) gap.push_back(0);
        else gap.back()++;
    int c = gap.size() - 1;             // количество самых высоких

    const long long NONE = -1e15;       // такой промежуток выбирать нельзя
    vector<long long> gain(c + 2, NONE);
    vector<int> L(c + 2), R(c + 2);
    vector<char> dead(c + 2, 0);
    priority_queue<pair<long long, int>> heap;
    for (int i = 0; i <= c + 1; i++) {
        L[i] = i - 1, R[i] = i + 1;
        if (i >= 1 && i <= c) {
            gain[i] = gap[i - 1] + gap[i];
            heap.push({gain[i], i});
        }
    }

    vector<int> best(c + 1, 0);         // best[k] — больше всего страусов на k фото
    long long sum = 0;
    for (int k = 1; k <= c; k++) {
        if (2 * k > c + 1) {            // все промежутки уже на фото
            best[k] = n - c + k;
            continue;
        }
        while (dead[heap.top().second] || heap.top().first != gain[heap.top().second]) heap.pop();
        int i = heap.top().second;
        heap.pop();
        sum += gain[i];
        best[k] = sum + k;
        int a = L[i], b = R[i];         // склеиваем i с соседями: «передумать» и взять их вместо i
        gain[i] = (a < 1 || b > c) ? NONE : gain[a] + gain[b] - gain[i];
        if (a >= 1) dead[a] = 1, L[i] = L[a], R[L[i]] = i;
        if (b <= c) dead[b] = 1, R[i] = R[b], L[R[i]] = i;
        heap.push({gain[i], i});
    }

    vector<int> ans(n + 1);
    for (int m = 1, k = 1; m <= n; m++) {
        while (best[k] < m) k++;
        ans[m] = k;
    }
    string out;
    for (int q = readInt(); q--;) out += to_string(ans[readInt()]) + '\n';
    fputs(out.c_str(), stdout);
}
