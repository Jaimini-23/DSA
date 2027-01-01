#include <bits/stdc++.h>
using namespace std;


int wordLadder_1(string startWord, string targetWord, vector<string>& wordList) {
    queue<pair<string, int>> q;
    q.push({startWord, 1});
    unordered_set<string> st(wordList.begin(), wordList.end());
    st.erase(startWord);

    while(!q.empty()) {
        string word = q.front().first;
        int steps = q.front().second;
        q.pop();

        if(word == targetWord) return steps;
        for(int i = 0; i < word.size(); i++) {
            char original = word[i];
            for(char ch = 'a'; ch <= 'z'; ch++) {
                word[i] = ch;
                if(st.find(word) != st.end()) {
                    st.erase(word);
                    q.push({word, steps + 1});
                }
            }
            word[i] = original;
        }
    }
    return 0;
}


vector<vector<string>> findSequences(string startWord, string targetWord, vector<string>& wordList) {        // word Ladder 2
    vector<vector<string>> ans;
    unordered_set<string> st(wordList.begin(),wordList.end());
    queue<vector<string>> q;
    q.push({startWord});

    if (!st.count(targetWord)) return ans;
    vector<string> usedOnLevel;                        // Stores words discovered at the current level
    usedOnLevel.push_back(startWord);
    int level = 0;

    while(!q.empty()) {
        vector<string>  vec = q.front();
        q.pop();
        
        // erase all words which has been used in the previous level to transform
        if(vec.size() > level) {
            level++;
            for(auto it: usedOnLevel) st.erase(it);
             usedOnLevel.clear();
        }

        string word = vec.back();                        // have to apply changes to the last word in vector to get next
        // store the answers
        if(word == targetWord) {
            if(ans.size() == 0) ans.push_back(vec);                          // The first sequence reaching the target is guaranteed to be shortest because BFS explores level by level
            else if(ans[0].size() == vec.size()) ans.push_back(vec);            // Because we need all shortest sequences, not longer ones
            continue;
        }

        for(int i = 0; i < word.size(); i++) {
            char original = word[i];
            for(char c = 'a'; c <= 'z'; c++) {
                word[i] = c;
                if(st.count(word) > 0) {       // Words discovered while processing paths of the same level are not erased until the next level begins
                    vec.push_back(word);
                    q.push(vec);
                    // mark as visited on the level
                    usedOnLevel.push_back(word);
                    vec.pop_back();                     // remove to get another vector (sequence)
                }
            }
            word[i] = original;
        }
    }
    return ans;
}


class Solution {                                // Optimal approach for Leetcode of word Ladder 2
    vector<vector<string>> ans;
    string b;
    unordered_map<string, int> mp;

private:
    void dfs(string word, vector<string>& seq) {
        if (word == b) {
            reverse(seq.begin(), seq.end());
            ans.push_back(seq);
            reverse(seq.begin(), seq.end());
            return;
        }

        int steps = mp[word];
        int sz = word.size();
        for (int i = 0; i < sz; i++) {
            char original = word[i];
            for (char ch = 'a'; ch <= 'z'; ch++) {
                word[i] = ch;
                if (mp.find(word) != mp.end() && mp[word] + 1 == steps) {
                    seq.push_back(word);
                    dfs(word, seq);
                    seq.pop_back();       // It removes the last word that we added to the current sequence, so we can explore other possible paths
                }
            }
            word[i] = original;
        }
    }

public:
    vector<vector<string>> findLadders(string beginWord, string endWord, vector<string>& wordList) {
        b = beginWord;
        unordered_set<string> st(wordList.begin(), wordList.end());
        queue<string> q;
        q.push(beginWord);
        mp[beginWord] = 1;

        int sz = beginWord.size();
        st.erase(beginWord);

        while (!q.empty()) {
            string word = q.front();
            int steps = mp[word];
            q.pop();

            if(word == endWord) break;
            for (int i = 0; i < sz; i++) {
                char original = word[i];
                for (char ch = 'a'; ch <= 'z'; ch++) {
                    word[i] = ch;
                    if (st.count(word)) {
                        q.push(word);
                        st.erase(word);
                        mp[word] = steps + 1;
                    }
                }
                word[i] = original;
            }
        }

        if (mp.find(endWord) != mp.end()) {
            vector<string> seq;
            seq.push_back(endWord);

            dfs(endWord, seq);
        }
        return ans;
    }
};


vector<int> dijkstra(int n, vector<vector<int>> adj[], int s) {             // Dijkstra's Algorithm
    // Dijkstra does not work correctly with negative edge weights. For those, consider Bellman-Ford
    // using Priority Queue, because edge weights can differ and we need the minimum distance first (to remove unnecessary iterations)
    // TC: O(E * logn)
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
    vector<int> dist(n);
    for(int i = 0; i < n; i++) dist[i] = 1e9;
    dist[s] = 0;
    pq.push({0,s});

    while(!pq.empty()) {
        int dis = pq.top().first;
        int node = pq.top().second;
        pq.pop();
        if(dis > dist[node]) continue;

        for(auto it: adj[node]) {
            int edgeWeight = it[1];
            int adjNode = it[0];
            if(dis + edgeWeight < dist[adjNode]) {
                dist[adjNode] = dis + edgeWeight;
                pq.push({dist[adjNode],adjNode});
            }
        }
    }
    return dist;


    // using Set, can remove the previously stored distance whenever a shorter path is found, ensuring that only the updated distance remains and avoiding unnecessary processing of outdated entries
    set<pair<int,int>> st;
    vector<int> d(n,1e9);
    st.insert({0,s});
    d[s] = 0;

    while(!st.empty()) {
        auto it = *(st.begin());
        int node = it.second;
        int dis = it.first;
        st.erase(it);

        for(auto it: adj[node]) {
            int adjNode = it[0];
            int edgeWeight = it[1];
            if(dis + edgeWeight < d[adjNode]) {
                st.erase({d[adjNode],adjNode});
                d[adjNode] = dis + edgeWeight;
                st.insert({d[adjNode],adjNode});
            }
        }
    }
    return d;
}


vector<int> shortestPath(int n, int m, vector<vector<int>>& edges) {
    vector<pair<int,int>> adj[n + 1];
    // Build adjacency list
    for(auto it : edges) {
        adj[it[0]].push_back({it[1], it[2]});
        adj[it[1]].push_back({it[0], it[2]});
    }
    
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
    vector<int> dist(n + 1, 1e9);
    vector<int> parent(n + 1);
    for(int i = 1; i <= n; i++) parent[i] = i;
    dist[1] = 0;
    pq.push({0, 1});

    // Dijkstra
    while(!pq.empty()) {
        auto it = pq.top();
        int node = it.second;
        int dis = it.first;
        pq.pop();

        for(auto it : adj[node]) {
            int adjNode = it.first;
            int edW = it.second;
            if(dis + edW < dist[adjNode]) {
                dist[adjNode] = dis + edW;
                pq.push({dis + edW, adjNode});
                parent[adjNode] = node;
            }
        }
    }

    // If destination is unreachable
    if(dist[n] == 1e9)
        return {-1};

    // Reconstruct path
    vector<int> path;
    int node = n;
    while(parent[node] != node) {               // Stops when we reach the source node (1)
        path.push_back(node);
        node = parent[node];
    }
    path.push_back(1);          // Add the source node separately
    reverse(path.begin(), path.end());     // Reverse to get source-to-destination order

    return path;
}


int shortestPath_Maze(vector<vector<int>> &grid, pair<int,int> source, pair<int,int> destination) {
    queue<pair<int,pair<int,int>>> q;        // BFS is sufficient here; Dijkstra is not needed because every valid move has an equal cost of 1.
    int n = grid.size();
    int m = grid[0].size();
    vector<vector<int>> dist(n, vector<int>(m,1e9));
    dist[source.first][source.second] = 0;
    q.push({0,{source.first,source.second}});

    int delRow[] = {-1, 0 , 1, 0};
    int delCol[] = {0, 1, 0, -1};
    while(!q.empty()) {
        auto it = q.front();
        q.pop();
        int dis = it.first;
        int row = it.second.first;
        int col = it.second.second;

        for(int i = 0; i < 4; i++) {
            int newr = row + delRow[i];
            int newc = col + delCol[i];

            if(newr >= 0 && newr < n && newc >= 0 && newc < m
                && grid[newr][newc] == 1 && dis + 1 < dist[newr][newc]) {
                    
                    dist[newr][newc] = dis + 1;
                    if(newr == destination.first && newc == destination.second) return dis + 1;
                    q.push({dis + 1, {newr, newc}});
                }
        }
    }
    return -1;
}


int minimumEffort(vector<vector<int>> &heights) {
    priority_queue<pair<int,pair<int,int>>, vector<pair<int,pair<int,int>>>, greater<pair<int,pair<int,int>>>> pq;
    int n = heights.size();
    int m = heights[0].size();
    vector<vector<int>> dist(n, vector<int> (m, 1e9));
    dist[0][0] = 0;
    pq.push({0,{0,0}});

    while(!pq.empty()) {
        auto it =  pq.top();
        pq.pop();
        int diff = it.first;
        int row = it.second.first;
        int col = it.second.second;
        if(row == n - 1 && col == m - 1) return diff;

        for(int delRow = -1; delRow <= 1; delRow++) {
            for(int delCol = -1; delCol <= 1; delCol++) {

                int nrow = row + delRow;
                int ncol = col + delCol;
                if(nrow >= 0 && nrow < n && ncol >= 0 && ncol < m) {

                    int newEffort = max(diff,(abs(heights[row][col] - heights[nrow][ncol])));
                    if(newEffort < dist[nrow][ncol]) {
                        dist[nrow][ncol] = newEffort;
                        pq.push({newEffort,{nrow,ncol}});
                    }
                }
            }
        }
    }
    return 0;
}


int cheapestFlight(int n, vector<vector<int>> &flights, int src, int dest, int k) {
    // BFS with a queue to track stops and cost (not ordinary BFS), not Dijkstra's algorithm (a cheaper path does not necessarily mean a better path when we have a stop constraint)
    vector<pair<int, int>> adj[n];
    for(auto it: flights) adj[it[0]].push_back({it[1],it[2]});
    // {stops, {node, dist}}
    queue<pair<int, pair<int, int>>> q;
    q.push({0, {src,0}});
    vector<int> dist(n, 1e9);
    dist[src] = 0;

    while(!q.empty()) {
        auto it = q.front();
        q.pop();
        int stops = it.first;
        int node = it.second.first;
        int cost = it.second.second;

        if(stops > k) continue;
        for(auto iter: adj[node]) {
            int adjNode = iter.first;
            int edW = iter.second;

            if(cost + edW < dist[adjNode] && stops <= k) {
                dist[adjNode] = cost + edW;
                q.push({stops + 1, {adjNode, cost + edW}});
            }
        }
    }
    if(dist[dest] == 1e9) return -1;
    return dist[dest];
}


int minimumMultiplications(vector<int> &arr, int start, int end) {
    if(start == end) return 0;
    // node, steps
    queue<pair<int,int>> q;
    q.push({start,0});
    vector<int> dist(100000, 1e9);
    dist[start] = 0;
    int mod = 100000;

    while(!q.empty()) {
        int node = q.front().first;
        int steps = q.front().second;
        q.pop();

        for(auto it: arr) {
            int num = (it * node) % mod;
            if(steps + 1 < dist[num]) {
                dist[num] = steps + 1;
                if(num == end) return steps + 1;
                q.push({num, steps + 1});
            }
        }
    }
    return -1;
}


int countPaths_withShortestDistance(int n, vector<vector<int>> &roads) {
    vector<pair<int,int>> adj[n];
    for(auto it: roads) {
        adj[it[0]].push_back({it[1],it[2]});
        adj[it[1]].push_back({it[0],it[2]});
    }

    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
    // {dis, node}
    pq.push({0,0});
    vector<int> dist(n, 1e9), ways(n,0);
    dist[0] = 0;
    ways[0] = 1;
    int mod = (int)(1e9 + 7);

    while(!pq.empty()) {
        int dis = pq.top().first;
        int node = pq.top().second;
        pq.pop();

        for(auto it: adj[node]) {
            int adjNode = it.first;
            int edW = it.second;
            if(dis + edW < dist[adjNode]) {
                // Found a shorter path to reach adjNode
                dist[adjNode] = dis + edW;
                pq.push({dis + edW, adjNode});
                ways[adjNode] = ways[node];
            }
            else if(dis + edW == dist[adjNode]) {
                // Found another path with the same shortest distance
                ways[adjNode] = (ways[adjNode] + ways[node]) % mod;
            }
        }
    }
    return ways[n - 1] % mod;
}


// Just like Dijkstra, but it can also handle negative edge weights and detect negative weight cycles.
// The main idea is: Relax all edges N-1 times.
// Works on Directed Graph, represent each undirected edge as two directed edges so that Bellman-Ford can process it.
// If there is no reachable negative-weight cycle, all shortest distances should now be finalized. Now perform one extra iteration (Nth iteration). If we can still reduce a distance, it means a reachable negative-weight cycle exists.
vector<int> bellmonFord(int V, vector<vector<int>> &edges, int s) {
    // TC: O(V * E)
    vector<int> dist(V, 1e9);
    dist[s] = 0;
    for(int i = 0; i < V-1; i++) {
        for(auto it: edges) {
            int u = it[0];
            int v = it[1];
            int wt = it[2];
            if(dist[u] != 1e9 && dist[u] + wt < dist[v]) dist[v] = dist[u] + wt;
        }
    }

    // nth relaxation to check negative cycle
    for(auto it: edges) {
        int u = it[0];
        int v = it[1];
        int wt = it[2];
        if(dist[u] != 1e9 && dist[u] + wt < dist[v]) return {-1};
    }
    return dist;
}


void floydWarshall(vector<vector<int>> &matrix) {
    // TC: O(V^3)
    int n = matrix.size();
    const int INF = 1e9;
    // Replace -1 with INF
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) {
            if(matrix[i][j] == -1) matrix[i][j] = INF;
            if(i == j) matrix[i][j] = 0;
        }
    }

    // Floyd-Warshall
    for(int k = 0; k < n; k++) {
        for(int i = 0; i < n; i++) {
            for(int j = 0; j < n; j++) {
                if(matrix[i][k] != INF && matrix[k][j] != INF) {
                    matrix[i][j] = min(matrix[i][j], matrix[i][k] + matrix[k][j]);
                }
            }
        }
    }

    // Negative cycle detection
    for(int i = 0; i < n; i++) {
        if(matrix[i][i] < 0) {
            cout << "Negative Cycle Detected";
            return;
        }
    }

    // Convert INF back to -1
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) {
            if(matrix[i][j] == INF) matrix[i][j] = -1;
        }
    }
}


int findCity(int n, int m, vector<vector<int>> &edges, int threshold) {
    
}


int prims(int v, vector<pair<int,int>> adj[]) {
    // number of edges in mst = v - 1
    // TC: O(ElogE) and SC: O(V + E)
    // min-heap: {wt,node,parent} 
    priority_queue<vector<int>, vector<vector<int>>, greater<vector<int>>> pq;
    int sum = 0;
    pq.push({0,0,-1});

    vector<int> vis(v,0);
    vector<pair<int,int>> mst;

    while(!pq.empty()) {
        auto it = pq.top();
        pq.pop();
        int wt = it[0];
        int node = it[1];
        int parent = it[2];

        if(vis[node] == 1) continue;
        vis[node] = 1;
        sum += wt;
        if(parent != -1) mst.push_back({parent,node});

        for(auto it: adj[node]) {
            int adjNode = it.first;
            int adjWt = it.second;

            if(!vis[adjNode]) pq.push({adjWt,adjNode,node});
        }
    }
    return sum;
}


class DisjointSet {
    vector<int> rank, parent;
    // vector<int> size;
public:
    vector<int> size;         // for use in question further
    DisjointSet(int n) {
        rank.resize(n + 1, 0);
        parent.resize(n + 1, 0);
        size.resize(n + 1, 0);
        for(int i = 0; i <= n; i++) {
            parent[i] = i;
            size[i] = 1;
        }
    }

    int findUPar(int node) {                        // Path Compression
        if(node == parent[node]) return node;
        return parent[node] = findUPar(parent[node]);
    }

    void unionByRank(int u, int v) {
        int ulp_u = findUPar(u);
        int ulp_v = findUPar(v);
        if(ulp_u == ulp_v) return;
        if(rank[ulp_u] < rank[ulp_v]) parent[ulp_u] = ulp_v;
        else if(rank[ulp_v] < rank[ulp_u]) parent[ulp_v] = ulp_u;
        else {
            parent[ulp_v] = ulp_u;
            rank[ulp_u]++;
        }
    }

    void unionBySize(int u, int v) {
        int ulp_u = findUPar(u);
        int ulp_v = findUPar(v);
        if(ulp_u == ulp_v) return;
        if(size[ulp_u] < size[ulp_v]) {
            parent[ulp_u] = ulp_v;
            size[ulp_v] += size[ulp_u];
        }
        else {

            parent[ulp_v] = ulp_u;
            size[ulp_u] += size[ulp_v];
        }
    }
};


int kruskalAlgo(int v, vector<vector<int>> adj[]) {                          // Return the total MST weight.
    // TC: O(V + E log E)
    // SC: O(V + E)
    vector<pair<int, pair<int,int>>> edges;
    for(int i = 0; i < v; i++) {
        for(auto it : adj[i]) {
            int adjNode = it[0];
            int wt = it[1];
            int node = i;

            edges.push_back({wt, {node, adjNode}});
        }
    }
    DisjointSet ds(v);

    sort(edges.begin(), edges.end());
    int mstWt = 0;
    for(auto it : edges) {
        int wt = it.first;
        int u = it.second.first;
        int v = it.second.second;

        if(ds.findUPar(u) != ds.findUPar(v)) {
            mstWt += wt;
            ds.unionBySize(u, v);
        }
    }
    return mstWt;
}


int numProvinces(vector<vector<int>> adj, int v) {     // using disjoint set
    DisjointSet ds(v);
    for(int i = 0; i < v; i++) {
        for(int j = 0; j < v ; j++) {
            if(adj[i][j] == 1) {
                ds.unionBySize(i, j);
            }
        }
    }
    int cnt = 0;
    for(int i = 0; i< v; i++) {
        if(ds.findUPar(i) == i) cnt++;
    }
    return cnt;
}


int noOfOperations(int n, vector<vector<int>> &edge) {               // Minimum Operations to Make Network Connected using Disjoint Set
    DisjointSet ds(n);
    int cntExtras = 0;
    for(auto it : edge) {
        int u = it[0];
        int v = it[1];
        if(ds.findUPar(u) == ds.findUPar(v)) cntExtras++;
        else ds.unionBySize(u, v);
    }

    int cntComp = 0;
    for(int i = 0; i < n; i++) {
        if(ds.findUPar(i) == i) cntComp++;        // can use ds.parent[i] == i, make sure parent is in public in class
    }
    int ans = cntComp - 1;
    if(cntExtras >= ans) return ans;
    return -1;
}


vector<vector<string>> accountsMerge(vector<vector<string>> &details) {
    int n = details.size();
    DisjointSet ds(n);
    unordered_map<string, int> mapMailNode;
    for(int i = 0; i < n; i++) {
        for(int j = 1; j < details[i].size(); j++) {
            string mail = details[i][j];
            if(mapMailNode.find(mail) == mapMailNode.end()) mapMailNode[mail] = i;
            else ds.unionBySize(i, mapMailNode[mail]);
        }
    }

    vector<vector<string>> mergeMail(n);
    for(auto it : mapMailNode) {
        string mail = it.first;
        int node = ds.findUPar(it.second);
        mergeMail[node].push_back(mail);
    }

    vector<vector<string>> ans;
    for(int i = 0; i < n; i++) {
        if(mergeMail[i].size() == 0) continue;
        sort(mergeMail[i].begin(),mergeMail[i].end());
        vector<string> temp;
        temp.push_back(details[i][0]);
        for(auto it : mergeMail[i]) temp.push_back(it);
        ans.push_back(temp);
    }
    return ans;
}


vector<int> noOfIslands(int n, int m, vector<vector<int>> &operators) {
    DisjointSet ds(n * m);
    int vis[n][m];
    memset(vis, 0, sizeof vis);
    int cnt = 0;
    vector<int> ans;
    for(auto it: operators) {
        int row = it[0];
        int col = it[1];
        if(vis[row][col] == 1) {
            ans.push_back(cnt);
            continue;
        }
        vis[row][col] = 1;
        cnt++;
        // row - 1, col
        // row, col + 1
        // row + 1, col
        // row, col - 1
        int dr[] = {-1,0,1,0};
        int dc[] = {0,1,0,-1};
        for(int ind = 0; ind < 4; ind++) {
            int adjr = row + dr[ind];
            int adjc = col + dc[ind];
            if(adjr >= 0 && adjr < n && adjc >= 0 && adjc < m) {
                if(vis[adjr][adjc] == 1) {
                    int nodeNo = row * m + col;
                    int adjNodeNo = adjr * m + adjc;
                    if(ds.findUPar(nodeNo) != ds.findUPar(adjNodeNo)) {
                        cnt--;
                        ds.unionBySize(nodeNo, adjNodeNo);
                    }
                }
            }
        }
        ans.push_back(cnt);
    }
    return ans;
}


int makingLargestIsland(vector<vector<int>> &grid) {
    int n = grid.size();
    DisjointSet ds(n * n);
    // Step 1
    for(int row = 0; row < n; row++) {
        for(int col = 0; col < n; col ++) {
            if(grid[row][col] == 0) continue;
            int dr[] = {0, 1, 0, -1};
            int dc[] = {1, 0, -1, 0};
            for(int ind = 0; ind < 4; ind++) {
                int newr = row + dr[ind];
                int newc = col + dc[ind];
                if(newr >= 0 && newr < n && newc >= 0 && newc < n && grid[newr][newc] == 1) {
                    int nodeNo = row * n + col;
                    int adjNodeNo = newr * n + newc;
                    ds.unionBySize(nodeNo, adjNodeNo);
                }
            }
        }
    }
    // step 2
    int mx = 0;
    for(int row = 0; row < n; row++) {
        for(int col = 0; col < n; col ++) {
            if(grid[row][col] == 1) continue;
            int dr[] = {0, 1, 0, -1};
            int dc[] = {1, 0, -1, 0};
            set<int> components;
            for(int ind = 0; ind < 4; ind++) {
                int newr = row + dr[ind];
                int newc = col + dc[ind];
                if(newr >= 0 && newr < n && newc >= 0 && newc < n && grid[newr][newc] == 1) {
                    components.insert(ds.findUPar(newr * n + newc));
                }
            }
            int sizeTotal = 0;
            for(auto it : components) {
                sizeTotal += ds.size[it];
            }
            mx = max(mx, sizeTotal + 1);
        }
    }
    for(int cellNo = 0; cellNo < n * n; cellNo++) {        // if gris involves all 1's only ( no zeroes)
        mx = max(mx, ds.size[ds.findUPar(cellNo)]);
    }
    return mx;
}


int maxRemove(vector<vector<int>> &stones, int n) {
    // Max stones removed = n - no of connected components
    int maxRow = 0;
    int maxCol = 0;
    for(auto it: stones) {
        maxRow = max(maxRow, it[0]);
        maxCol = max(maxCol, it[1]);
    }
    DisjointSet ds(maxRow + maxCol + 1);
    unordered_map<int, int> stoneNodes;
    for(auto it : stones) {
        int nodeRow = it[0];
        int nodeCol = it[1] + maxRow + 1;
        ds.unionBySize(nodeRow, nodeCol);
        stoneNodes[nodeRow] = 1;
        stoneNodes[nodeCol] = 1;
    }

    int cnt = 0;
    for(auto it : stoneNodes) {
        if(ds.findUPar(it.first) == it.first) cnt++;
    }
    return n - cnt;
}




