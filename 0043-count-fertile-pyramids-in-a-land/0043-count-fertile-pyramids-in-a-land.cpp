
class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {
        int m = grid.size();
        int n = grid[0].size();

        auto count = [&](bool inverse) {
            vector<vector<int>> dp = grid;
            int total = 0;

            if (!inverse) {
                // Downward pyramids
                for (int i = m - 2; i >= 0; i--) {
                    for (int j = 1; j < n - 1; j++) {
                        if (dp[i][j] == 1) {
                            dp[i][j] = 1 + min({
                                dp[i + 1][j - 1],
                                dp[i + 1][j],
                                dp[i + 1][j + 1]
                            });

                            total += dp[i][j] - 1;
                        }
                    }
                }
            }
            else {
                // Inverse pyramids
                for (int i = 1; i < m; i++) {
                    for (int j = 1; j < n - 1; j++) {
                        if (dp[i][j] == 1) {
                            dp[i][j] = 1 + min({
                                dp[i - 1][j - 1],
                                dp[i - 1][j],
                                dp[i - 1][j + 1]
                            });

                            total += dp[i][j] - 1;
                        }
                    }
                }
            }

            return total;
        };

        return count(false) + count(true);
    }
};
