class Solution {
public:

    vector<int> parent, rankv;

    int find(int x) {
        if (parent[x] == x)
            return x;

        return parent[x] = find(parent[x]);
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);

        if (a == b)
            return;

        if (rankv[a] < rankv[b])
            swap(a, b);

        parent[b] = a;

        if (rankv[a] == rankv[b])
            rankv[a]++;
    }

    vector<bool> friendRequests(
        int n,
        vector<vector<int>>& restrictions,
        vector<vector<int>>& requests
    ) {

        parent.resize(n);
        rankv.assign(n, 0);

        // Initially every person is in a separate group
        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }

        vector<bool> result;

        for (auto &request : requests) {

            int u = request[0];
            int v = request[1];

            int rootU = find(u);
            int rootV = find(v);

            // Already in the same group
            if (rootU == rootV) {
                result.push_back(true);
                continue;
            }

            bool allowed = true;

            // Check every restriction
            for (auto &r : restrictions) {

                int x = r[0];
                int y = r[1];

                int rootX = find(x);
                int rootY = find(y);

                // After merging rootU and rootV,
                // x and y would become connected
                if ((rootX == rootU && rootY == rootV) ||
                    (rootX == rootV && rootY == rootU)) {

                    allowed = false;
                    break;
                }
            }

            if (allowed) {
                unite(u, v);
                result.push_back(true);
            }
            else {
                result.push_back(false);
            }
        }

        return result;
    }
};