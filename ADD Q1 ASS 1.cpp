#include <bits/stdc++.h>
using namespace std;
bool can(int X, vector<int>& A, int M) {
    int segments = 1;
    int currOR = 0;
    for (int i = 0; i < A.size(); i++) {
        if ((currOR | A[i]) <= X) {
            currOR |= A[i];
        } else {
            segments++;
            currOR = A[i];
            if (segments > M) return false;
        }
    }
    return true;
}
int minimizeMaxOR(vector<int>& A, int M) {
    int low = 0, high = 0;
    for (int i = 0; i < A.size(); i++) {
        low = max(low, A[i]);
        high |= A[i];
    }
    int ans = high;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (can(mid, A, M)) {
            ans = mid;
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }
    return ans;
}
int main() {
    int N, M;
    cin >> N >> M;
    vector<int> A(N);
    for (int i = 0; i < N; i++) cin >> A[i];
    cout << minimizeMaxOR(A, M);
    return 0;
}
