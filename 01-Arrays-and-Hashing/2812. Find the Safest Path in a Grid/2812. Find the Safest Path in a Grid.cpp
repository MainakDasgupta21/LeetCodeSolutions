1class Solution {
2public:
3    vector<vector<int>> dir = {{1,0},{-1,0},{0,1},{0,-1}};
4
5    int maximumSafenessFactor(vector<vector<int>>& grid) {
6        int n = grid.size();
7
8        vector<vector<int>> dist(n, vector<int>(n, INT_MAX));
9        queue<pair<int,int>> q;
10
11        // Multi-source BFS from all thieves
12        for(int i = 0; i < n; i++) {
13            for(int j = 0; j < n; j++) {
14                if(grid[i][j] == 1) {
15                    dist[i][j] = 0;
16                    q.push({i, j});
17                }
18            }
19        }
20
21        while(!q.empty()) {
22            auto [x, y] = q.front();
23            q.pop();
24
25            for(auto &d : dir) {
26                int nx = x + d[0];
27                int ny = y + d[1];
28
29                if(nx >= 0 && ny >= 0 && nx < n && ny < n &&
30                   dist[nx][ny] == INT_MAX) {
31                    dist[nx][ny] = dist[x][y] + 1;
32                    q.push({nx, ny});
33                }
34            }
35        }
36
37        priority_queue<vector<int>> pq;
38        vector<vector<int>> vis(n, vector<int>(n, 0));
39
40        pq.push({dist[0][0], 0, 0});
41
42        while(!pq.empty()) {
43            auto cur = pq.top();
44            pq.pop();
45
46            int safe = cur[0];
47            int x = cur[1];
48            int y = cur[2];
49
50            if(vis[x][y]) continue;
51            vis[x][y] = 1;
52
53            if(x == n - 1 && y == n - 1)
54                return safe;
55
56            for(auto &d : dir) {
57                int nx = x + d[0];
58                int ny = y + d[1];
59
60                if(nx >= 0 && ny >= 0 && nx < n && ny < n &&
61                   !vis[nx][ny]) {
62                    pq.push({min(safe, dist[nx][ny]), nx, ny});
63                }
64            }
65        }
66
67        return 0;
68    }
69};