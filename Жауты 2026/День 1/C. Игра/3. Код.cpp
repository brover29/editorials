#include <bits/stdc++.h>
using namespace std;

int AskBob(int x, int y);
pair<int, int> AskAlice();
void AnswerToAlice(int c);

// План: Бобу достаются группы A и C, Алисе — B и D.
void Alice(int n) {
    int a = (n - 1) / 2, K = n / 2 + 1;
    vector<int> A, B, C, D;
    for (int x = 1; x <= 2 * n; x++) {
        if (x <= a) A.push_back(x);
        else if (x <= 2 * a + 1) B.push_back(x);
        else if (x <= n + a + 1) C.push_back(x);
        else D.push_back(x);
    }
    bool blocked = false;   // в прошлом раунде Боб взял большее
    bool reserve = false;   // у Алисы есть запас над планом
    auto ask = [&](vector<int>& P, int i, vector<int>& Q, int j) {
        int x = P[i], y = Q[j];
        P.erase(P.begin() + i);
        Q.erase(Q.begin() + j);
        return AskBob(x, y) == max(x, y);
    };
    for (int round = 0; round < n; round++) {
        bool larger;
        if (blocked && !A.empty() && !D.empty()) {
            ask(A, 0, D, D.size() - 1);                 // правило 1: края
            blocked = false;
            continue;
        }
        if (blocked || reserve) {                       // правило 3: внутри половины
            if (A.size() >= C.size()) larger = ask(A, A.size() - 1, B, B.size() - 1);
            else larger = ask(C, 0, D, 0);
            blocked = false;
            if (larger) blocked = true, reserve = false;
        } else {                                        // правило 2: середина, разность >= K
            int i = min(B.size(), C.size()) - 1;
            assert(C.back() - B[i] >= K);
            larger = ask(B, i, C, C.size() - 1);
            if (larger) blocked = true;
            else reserve = true;
        }
    }
}

void Bob(int n) {
    int half = (n % 2 ? n : n - 1);     // граница между маленькими и большими
    bool takeLarger = true;             // чередуем только на парах из разных половин
    for (int round = 0; round < n; round++) {
        auto [x, y] = AskAlice();
        if (x > y) swap(x, y);
        if (x <= half && half < y) {
            AnswerToAlice(takeLarger ? y : x);
            takeLarger = !takeLarger;
        } else {
            AnswerToAlice(x);
        }
    }
}
