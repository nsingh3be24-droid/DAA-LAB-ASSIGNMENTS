#include <bits/stdc++.h>
using namespace std;
int main() {
    int N;
    cin >> N;
    vector<long long> A(N);
    for (int i = 0; i < N; i++) cin >> A[i];
    if (N == 1) {
        cout << A[0];
        return 0;
    }
    long long mn = A[0], mx = A[0];
    for (int i = 1; i < N; i++) {
        mn = min(mn, A[i]);
        mx = max(mx, A[i]);
    }
    cout << mn + mx;
    return 0;
}
