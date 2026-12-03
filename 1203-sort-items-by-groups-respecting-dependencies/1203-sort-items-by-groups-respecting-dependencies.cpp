
class Solution {
public:

    vector<int> topoSort(vector<vector<int>>& adj,
                         vector<int>& indegree,
                         vector<int>& nodes) {

        queue<int> q;

        for (int node : nodes) {
            if (indegree[node] == 0) {
                q.push(node);
            }
        }

        vector<int> ans;

        while (!q.empty()) {

            int u = q.front();
            q.pop();

            ans.push_back(u);

            for (int v : adj[u]) {

                indegree[v]--;

                if (indegree[v] == 0) {
                    q.push(v);
                }
            }
        }

        if (ans.size() != nodes.size()) {
            return {};
        }

        return ans;
    }

    vector<int> sortItems(int n, int m,
                          vector<int>& group,
                          vector<vector<int>>& beforeItems) {

        // Assign unique groups to ungrouped items

        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = m++;
            }
        }

        vector<vector<int>> groupGraph(m);
        vector<vector<int>> itemGraph(n);

        vector<int> groupIndegree(m, 0);
        vector<int> itemIndegree(n, 0);

        // Build both graphs

        for (int i = 0; i < n; i++) {

            for (int j : beforeItems[i]) {

                if (group[i] == group[j]) {

                    itemGraph[j].push_back(i);
                    itemIndegree[i]++;

                } else {

                    groupGraph[group[j]].push_back(group[i]);
                    groupIndegree[group[i]]++;

                }
            }
        }

        // Store items according to groups

        vector<vector<int>> groupItems(m);

        for (int i = 0; i < n; i++) {
            groupItems[group[i]].push_back(i);
        }

        // Topological sort of groups

        vector<int> allGroups;

        for (int i = 0; i < m; i++) {
            allGroups.push_back(i);
        }

        vector<int> sortedGroups =
            topoSort(groupGraph, groupIndegree, allGroups);

        if (sortedGroups.size() != m) {
            return {};
        }

        // Topological sort of items inside each group

        vector<int> result;

        for (int g : sortedGroups) {

            vector<int> sortedItems =
                topoSort(itemGraph, itemIndegree, groupItems[g]);

            if (sortedItems.size() != groupItems[g].size()) {
                return {};
            }

            for (int item : sortedItems) {
                result.push_back(item);
            }
        }

        return result;
    }
};
