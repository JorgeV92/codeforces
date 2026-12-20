#include <algorithm>
#include <iostream>
int main() {
    std::ios::sync_with_stdio(false); std::cin.tie(nullptr);
    int T; std::cin >> T;
    while (T--) {
        int a, b; std::cin >> a >> b;
        if (a == b) {
            std::cout << -1 << '\n';
            continue;
        }
        int ans = std::max(a, b);
        auto check = [&](int x, int y) {
            for (int d = 1; 1LL * d * d <= x; d++) {
                if (x % d != 0) continue;
                int other = x / d;
                if (y % d != 0) ans = std::min(ans, d);
                if (y % other != 0) ans = std::min(ans, other);
            }
        };
        check(a, b);
        check(b, a);
        std::cout << ans << '\n';
    }
    return 0;
}
