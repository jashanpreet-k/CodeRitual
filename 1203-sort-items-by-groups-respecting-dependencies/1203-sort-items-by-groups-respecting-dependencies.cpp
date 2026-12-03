class Solution {
public:
    vector<int> topoSort(vector<vector<int>>& adj,
                         vector<int>& indegree, int n) {
        queue<int> q;
        vector<int> order;

        for (int i = 0; i < n; i++) {
            if (indegree[i] == 0)
                q.push(i);
        }

        while (!q.empty()) {
            int node = q.front();
            q.pop();

            order.push_back(node);

            for (auto next : adj[node]) {
                indegree[next]--;

                if (indegree[next] == 0)
                    q.push(next);
            }
        }

        if (order.size() != n)
            return {};

        return order;
    }

    vector<int> sortItems(int n, int m,
                          vector<int>& group,
                          vector<vector<int>>& beforeItems) {

        // 1. Assign groups to ungrouped items
        for (int i = 0; i < n; i++) {
            if (group[i] == -1)
                group[i] = m++;
        }

        // 2. Create both graphs
        vector<vector<int>> itemAdj(n), groupAdj(m);
        vector<int> itemIndegree(n, 0);
        vector<int> groupIndegree(m, 0);

        for (int v = 0; v < n; v++) {
            for (auto u : beforeItems[v]) {

                // Item dependency
                itemAdj[u].push_back(v);
                itemIndegree[v]++;

                // Group dependency
                if (group[u] != group[v]) {
                    groupAdj[group[u]].push_back(group[v]);
                    groupIndegree[group[v]]++;
                }
            }
        }

        // 3. Topological sorting
        vector<int> itemOrder =
            topoSort(itemAdj, itemIndegree, n);

        vector<int> groupOrder =
            topoSort(groupAdj, groupIndegree, m);

        if (itemOrder.size() != n ||
            groupOrder.size() != m)
            return {};

        // 4. Store sorted items in their groups
        vector<vector<int>> groupedItems(m);

        for (auto item : itemOrder) {
            groupedItems[group[item]].push_back(item);
        }

        // 5. Combine according to group order
        vector<int> ans;

        for (auto g : groupOrder) {
            for (auto item : groupedItems[g]) {
                ans.push_back(item);
            }
        }

        return ans;
    }
};