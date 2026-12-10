class Solution {
public:

    vector<int> topoSort(vector<vector<int>>& adj,
                         vector<int>& indegree) {

        int n = adj.size();

        queue<int> q;
        vector<int> ans;

        for(int i = 0; i < n; i++) {
            if(indegree[i] == 0) {
                q.push(i);
            }
        }

        while(!q.empty()) {

            int node = q.front();
            q.pop();

            ans.push_back(node);

            for(int nbr : adj[node]) {

                indegree[nbr]--;

                if(indegree[nbr] == 0) {
                    q.push(nbr);
                }
            }
        }

        if(ans.size() != n) {
            return {};
        }

        return ans;
    }

    vector<int> sortItems(int n, int m,
                          vector<int>& group,
                          vector<vector<int>>& beforeItems) {

        // Step 1: Assign unique groups to ungrouped items
        for(int i = 0; i < n; i++) {
            if(group[i] == -1) {
                group[i] = m++;
            }
        }

        // Step 2: Create two graphs
        vector<vector<int>> groupGraph(m);
        vector<vector<int>> itemGraph(n);

        vector<int> groupIndegree(m, 0);
        vector<int> itemIndegree(n, 0);

        // Step 3: Build graphs
        for(int v = 0; v < n; v++) {

            for(int u : beforeItems[v]) {

                // Item dependency
                itemGraph[u].push_back(v);
                itemIndegree[v]++;

                // Group dependency
                if(group[u] != group[v]) {

                    groupGraph[group[u]].push_back(group[v]);
                    groupIndegree[group[v]]++;
                }
            }
        }

        // Step 4: Topological sort of groups
        vector<int> groupOrder =
            topoSort(groupGraph, groupIndegree);

        if(groupOrder.empty()) {
            return {};
        }

        // Step 5: Topological sort of items
        vector<int> itemOrder =
            topoSort(itemGraph, itemIndegree);

        if(itemOrder.empty()) {
            return {};
        }

        // Step 6: Put items into their respective groups
        vector<vector<int>> bucket(m);

        for(int item : itemOrder) {
            bucket[group[item]].push_back(item);
        }

        // Step 7: Construct final answer
        vector<int> ans;

        for(int g : groupOrder) {

            for(int item : bucket[g]) {
                ans.push_back(item);
            }
        }

        return ans;
    }
};