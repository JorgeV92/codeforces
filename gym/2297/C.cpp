#include <iostream>
int main() {
    std::ios::sync_with_stdio(false); std::cin.tie(nullptr);
    int T; std::cin >> T;
    while (T--) {
        int n; std::cin >> n;
        int total = 0;
        for (int i = n - n % 4; i < n; i++) total ^= i;
        int ans = 2;
        if (total == n) ans = 0;
        else if (total == 0) ans = 1;
        std::cout << ans << '\n';
    }
    return 0;
}
