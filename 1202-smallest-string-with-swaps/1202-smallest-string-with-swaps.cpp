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

    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {

        int n = s.size();

        parent.resize(n);
        rankv.assign(n, 0);

        // Initially every index is its own parent
        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }

        // Create connected components
        for (auto &p : pairs) {
            unite(p[0], p[1]);
        }

        // Store characters belonging to each component
        unordered_map<int, vector<int>> groups;

        for (int i = 0; i < n; i++) {
            groups[find(i)].push_back(i);
        }

        // For every component
        for (auto &it : groups) {

            vector<int> indices = it.second;

            vector<char> chars;

            // Get characters
            for (int index : indices) {
                chars.push_back(s[index]);
            }

            // Sort indices and characters
            sort(indices.begin(), indices.end());
            sort(chars.begin(), chars.end());

            // Put smallest characters at smallest indices
            for (int i = 0; i < indices.size(); i++) {
                s[indices[i]] = chars[i];
            }
        }

        return s;
    }
};