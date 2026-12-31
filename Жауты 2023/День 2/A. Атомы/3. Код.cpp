#include <algorithm>
#include <iostream>
#include <set>
using namespace std;

int n;
int b[100005], k[100005];
pair<int, int> a[100005];              // жёлтые: координата и энергия, слева направо
int L[100005], R[100005];              // сколько синих слева от жёлтого i, сколько зелёных справа

long long calc(int t) {                // лучшая сумма ровно для t реакций, -1 если нельзя
    if (t > R[1]) return -1;
    multiset<int> bag;                 // атомы, про которые ещё не решили
    long long sum = 0;
    int taken = 0;                     // сколько атомов уже взяли точно
    for (int i = 1; i <= n; i++) {
        bag.insert(a[i].second);
        if (taken + (int)bag.size() > min(t, L[i]))
            bag.erase(bag.begin());    // лишний самый слабый
        while (taken < t - R[i + 1]) { // дальше зелёных не хватит
            if (bag.empty()) return -1;
            sum += *bag.rbegin();      // берём самый сильный
            bag.erase(--bag.end());
            taken++;
        }
    }
    return sum;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> b[i];
    for (int i = 1; i <= n; i++) cin >> k[i];
    for (int i = 1; i <= n; i++) cin >> a[i].first;
    for (int i = 1; i <= n; i++) cin >> a[i].second;
    sort(b + 1, b + n + 1);
    sort(k + 1, k + n + 1);
    sort(a + 1, a + n + 1);
    for (int i = 1; i <= n; i++) {
        L[i] = upper_bound(b + 1, b + n + 1, a[i].first) - (b + 1);
        R[i] = (k + n + 1) - lower_bound(k + 1, k + n + 1, a[i].first);
    }
    int l = 0, r = n;                  // ищем вершину горки
    while (l < r) {
        int m = (l + r) / 2;
        if (calc(m + 1) > calc(m)) l = m + 1;
        else r = m;
    }
    cout << calc(l) << "\n";
}
