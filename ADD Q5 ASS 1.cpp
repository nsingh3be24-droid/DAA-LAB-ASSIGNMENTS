#include <bits/stdc++.h>
using namespace std;
bool canFit(long long S, long long N, long long W, long long H) {
    return (S / W) * (S / H) >= N;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    int T;
    cin >> T;
    while (T--) {
        long long N, W, H;
        cin >> N >> H >> W;
        long long low = 0, high = 1;
        while (!canFit(high, N, W, H)) {
            high *= 2;
        }
        long long ans = high;
        while (low <= high) {
            long long mid = low + (high - low) / 2;
            if (canFit(mid, N, W, H)) {
                ans = mid;
                high = mid - 1;
            } else {
                low = mid + 1;
            }
        }
        cout << ans << "\n";
    }
    return 0;
}
