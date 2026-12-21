#include <cstdint>
#include <cstring>
#include <string>

class Solution {
    // State: visited[i][j][diff + 1000]
    // Since max consecutive digits is 3 (max val 999), diff is strictly in [-999, 999].
    uint8_t visited[41][41][2000];
    int n, m;
    const char* a;
    const char* b;

    static inline bool is_digit(char c) {
        return static_cast<unsigned>(c - '0') <= 9u;
    }

    bool dfs(int i, int j, int diff) {
        if (i == n && j == m) {
            return diff == 0;
        }

        uint8_t& vis = visited[i][j][diff + 1000];
        if (vis) return false;
        vis = 1;

        // 1. Expand consecutive digits in s1
        if (i < n && is_digit(a[i])) {
            int val = 0;
            for (int k = i; k < n && is_digit(a[k]); ++k) {
                val = val * 10 + (a[k] - '0');
                if (dfs(k + 1, j, diff + val)) return true;
            }
            return false;
        }

        // 2. Expand consecutive digits in s2
        if (j < m && is_digit(b[j])) {
            int val = 0;
            for (int k = j; k < m && is_digit(b[k]); ++k) {
                val = val * 10 + (b[k] - '0');
                if (dfs(i, k + 1, diff - val)) return true;
            }
            return false;
        }

        // 3. Both pointers are at letters (or one string is exhausted)
        if (diff > 0) {
            // s1 has extra wildcard characters; consume one letter from s2
            return j < m && dfs(i, j + 1, diff - 1);
        }
        if (diff < 0) {
            // s2 has extra wildcard characters; consume one letter from s1
            return i < n && dfs(i + 1, j, diff + 1);
        }

        // diff == 0: both must have matching letters
        return i < n && j < m && a[i] == b[j] && dfs(i + 1, j + 1, 0);
    }

public:
    bool possiblyEquals(const std::string& s1, const std::string& s2) {
        n = static_cast<int>(s1.size());
        m = static_cast<int>(s2.size());
        a = s1.data();
        b = s2.data();
        std::memset(visited, 0, sizeof(visited));
        return dfs(0, 0, 0);
    }
};