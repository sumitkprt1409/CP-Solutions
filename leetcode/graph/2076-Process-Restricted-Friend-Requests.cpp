
class Solution {
public:
    vector<int> par, sz;

    int find(int x) {
        if(par[x] == x) return x;
        return par[x] = find(par[x]);
    }

    void unite(int u, int v) {
        u = find(u);
        v = find(v);

        if(u == v) return;

        if(sz[u] < sz[v]) swap(u, v);

        par[v] = u;
        sz[u] += sz[v];
    }

    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions,
                                vector<vector<int>>& requests) {

        par.resize(n);
        sz.assign(n, 1);

        for(int i = 0; i < n; i++) {
            par[i] = i;
        }

        vector<bool> ans;

        for(auto &req : requests) {
            int u = find(req[0]);
            int v = find(req[1]);

            if(u == v) {
                ans.push_back(true);
                continue;
            }

            bool flag = true;

            for(auto &r : restrictions) {
                int x = find(r[0]);
                int y = find(r[1]);

                if((x == u && y == v) || (x == v && y == u)) {
                    flag = false;
                    break;
                }
            }

            if(flag) {
                unite(u, v);
                ans.push_back(true);
            }
            else {
                ans.push_back(false);
            }
        }

        return ans;
    }
};
