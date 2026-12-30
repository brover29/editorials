#include "transmitter.h"
#include <vector>
using namespace std;

vector<int> guess(int n) {
    vector<int> pos;                            // pos[j] — откуда пришёл j-й дошедший бит
    for (int k = 0; (1 << k) < n; k++) {        // передаём k-й двоичный разряд номера
        vector<int> b(n);
        for (int i = 0; i < n; i++) b[i] = i >> k & 1;
        vector<int> got = transmit(b);
        pos.resize(got.size());
        for (size_t j = 0; j < got.size(); j++) pos[j] |= got[j] << k;
    }
    vector<int> broken;                         // номера, которых нет среди дошедших
    size_t j = 0;
    for (int i = 0; i < n; i++)
        if (j < pos.size() && pos[j] == i) j++;
        else broken.push_back(i);
    return broken;
}
