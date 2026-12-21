
class Solution {
public:
    int n, m;
    unordered_set<long long> vis;

    bool dfs(int i, int j, int diff, string &s1, string &s2) {

        if (i == n && j == m) {
            return diff == 0;
        }

        long long key = ((long long)i * (m + 1) + j) * 40001
                        + diff + 20000;

        if (vis.count(key)) return false;

        vis.insert(key);

        // Read numbers from s1
        int num = 0;

        for (int k = i; k < n && isdigit(s1[k]); k++) {
            num = num * 10 + (s1[k] - '0');

            if (dfs(k + 1, j, diff + num, s1, s2))
                return true;
        }

        // Read numbers from s2
        num = 0;

        for (int k = j; k < m && isdigit(s2[k]); k++) {
            num = num * 10 + (s2[k] - '0');

            if (dfs(i, k + 1, diff - num, s1, s2))
                return true;
        }

        // s1 has extra unmatched characters
        if (diff < 0 && i < n && isalpha(s1[i])) {
            if (dfs(i + 1, j, diff + 1, s1, s2))
                return true;
        }

        // s2 has extra unmatched characters
        if (diff > 0 && j < m && isalpha(s2[j])) {
            if (dfs(i, j + 1, diff - 1, s1, s2))
                return true;
        }

        // Both characters must match
        if (diff == 0 && i < n && j < m &&
            isalpha(s1[i]) && isalpha(s2[j]) &&
            s1[i] == s2[j]) {

            if (dfs(i + 1, j + 1, 0, s1, s2))
                return true;
        }

        return false;
    }

    bool possiblyEquals(string s1, string s2) {

        n = s1.size();
        m = s2.size();

        vis.clear();

        return dfs(0, 0, 0, s1, s2);
    }
};
