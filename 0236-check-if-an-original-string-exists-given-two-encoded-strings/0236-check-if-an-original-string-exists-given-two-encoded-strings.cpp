
class Solution {
public:
    unordered_set<string> visited;

    bool dfs(string& s1, string& s2, int i, int j, int diff) {

        string key = to_string(i) + "," +
                     to_string(j) + "," +
                     to_string(diff);

        if (visited.count(key)) return false;
        visited.insert(key);

        if (i == s1.size() && j == s2.size()) {
            return diff == 0;
        }

        // Parse digits from s1
        for (int k = i, num = 0;
             k < s1.size() && isdigit(s1[k]); k++) {

            num = num * 10 + (s1[k] - '0');

            if (dfs(s1, s2, k + 1, j, diff + num))
                return true;
        }

        // Parse digits from s2
        for (int k = j, num = 0;
             k < s2.size() && isdigit(s2[k]); k++) {

            num = num * 10 + (s2[k] - '0');

            if (dfs(s1, s2, i, k + 1, diff - num))
                return true;
        }

        // s1 has extra unmatched characters
        if (diff > 0 && j < s2.size() &&
            isalpha(s2[j])) {

            if (dfs(s1, s2, i, j + 1, diff - 1))
                return true;
        }

        // s2 has extra unmatched characters
        else if (diff < 0 && i < s1.size() &&
                 isalpha(s1[i])) {

            if (dfs(s1, s2, i + 1, j, diff + 1))
                return true;
        }

        // Both sides are aligned
        else if (diff == 0 &&
                 i < s1.size() && j < s2.size() &&
                 isalpha(s1[i]) && isalpha(s2[j]) &&
                 s1[i] == s2[j]) {

            if (dfs(s1, s2, i + 1, j + 1, 0))
                return true;
        }

        return false;
    }

    bool possiblyEquals(string s1, string s2) {
        visited.clear();
        return dfs(s1, s2, 0, 0, 0);
    }
};
