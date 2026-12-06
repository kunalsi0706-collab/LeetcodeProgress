class Solution {
public:

    unordered_map<int, vector<int>> adj;
    unordered_map<int, int> indeg, outdeg;

    vector<int> path;

    void dfs(int node) {

        while(!adj[node].empty()) {

            int next = adj[node].back();
            adj[node].pop_back();

            dfs(next);
        }

        path.push_back(node);
    }

    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {

        // Build graph
        for(auto &p : pairs) {

            int u = p[0];
            int v = p[1];

            adj[u].push_back(v);

            outdeg[u]++;
            indeg[v]++ ;
        }

        // Find starting node
        int start = pairs[0][0];

        for(auto &it : outdeg) {

            int node = it.first;

            if(outdeg[node] - indeg[node] == 1) {
                start = node;
                break;
            }
        }

        // Hierholzer's algorithm
        dfs(start);

        reverse(path.begin(), path.end());

        // Construct answer
        vector<vector<int>> ans;

        for(int i = 1; i < path.size(); i++) {

            ans.push_back({
                path[i-1],
                path[i]
            });
        }

        return ans;
    }
};