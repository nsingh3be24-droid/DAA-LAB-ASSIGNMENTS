#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, k;
    cin >> n >> k;
    vector<long long> A(n), B(n);
    for (int i = 0; i < n; i++) {
        cin >> A[i];
        B[i] = A[i];
    }
    sort(B.begin(), B.end());
    long long specialty = 0;
    for (int i = 0; i < n; i++) {
        int cntGreater = n - (upper_bound(B.begin(), B.end(), A[i]) - B.begin());
        if (cntGreater >= k) {
            specialty += A[i];
        }
    }
    cout << specialty;
    return 0;
}
