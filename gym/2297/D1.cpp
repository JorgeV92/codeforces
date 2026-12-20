#include <iostream>
#include <numeric>
using i64 = long long;
int main() {
    std::ios::sync_with_stdio(false); std::cin.tie(nullptr);
    int T; std::cin >> T;
    while (T--) {
        int n, m; std::cin >> n >> m;
        i64 sum = 0;
        for (int i = 0; i < n; i++) {
            int a; std::cin >> a;
            sum += a;
        }
        int g = std::gcd(n - 1, m);
        i64 limit = 1LL * n * (m - 1);
        i64 loss = (limit - sum) % g;
        std::cout << limit - loss << '\n';
    }
    return 0;
}
