#include <bits/stdc++.h>

bool check(int n, std::vector<int>& v) {
    for (int k = 0; k < n; k++) {
        int size = 1 << k;

        for (int i = 0; i < size; ++i) {
            if (v[i] <= v[i + size]) return false;
        }
    }
    return true;
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    
    int size = 1 << n;
    std::vector<int> s(size);
    
    for (int i(0); i < size; ++i) std::cin >> s[i];

    std::sort(s.begin(), s.end(), std::greater<int>());
    std::cout << (check(n, s) ? "Yes" : "No");
    
    return 0;
}
