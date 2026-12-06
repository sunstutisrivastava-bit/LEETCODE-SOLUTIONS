
class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {

        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> in, out;

        for (auto &p : pairs) {
            adj[p[0]].push_back(p[1]);
            out[p[0]]++;
            in[p[1]]++;
        }

        int start = pairs[0][0];

        for (auto &it : out) {
            int node = it.first;

            if (out[node] - in[node] == 1) {
                start = node;
                break;
            }
        }

        vector<int> st;
        vector<int> path;

        st.push_back(start);

        while (!st.empty()) {

            int node = st.back();

            if (!adj[node].empty()) {

                int next = adj[node].back();
                adj[node].pop_back();

                st.push_back(next);
            }
            else {
                path.push_back(node);
                st.pop_back();
            }
        }

        reverse(path.begin(), path.end());

        vector<vector<int>> ans;

        for (int i = 0; i + 1 < path.size(); i++) {
            ans.push_back({path[i], path[i + 1]});
        }

        return ans;
    }
};
