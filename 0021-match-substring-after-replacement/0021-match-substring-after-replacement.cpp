class Solution {
public:
    bool matchReplacement(string s, string sub,
                          vector<vector<char>>& mappings) {

        bool mp[128][128] = {};

        for(auto &p : mappings) {
            mp[p[0]][p[1]] = true;
        }

        int n = s.size();
        int m = sub.size();

        for(int i = 0; i <= n-m; i++) {

            bool flag = true;

            for(int j = 0; j < m; j++) {

                if(sub[j] == s[i+j])
                    continue;

                if(!mp[sub[j]][s[i+j]]) {
                    flag = false;
                    break;
                }
            }

            if(flag)
                return true;
        }

        return false;
    }
};