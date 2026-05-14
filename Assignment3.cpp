#include<bits/stdc++.h>
using namespace std;
vector<int> selection_sort(vector<int> &v ){
    int n=v.size();
    for(int i=0;i<n;i++){
        int min_ind=i;
        for(int j=i;j<n;j++){
            if(v[j]<v[min_ind]){
                min_ind=j;
            }
        }
        swap(v[i],v[min_ind]);
    } 
    return v;
}
void Dijkstras() {
    int n;
    cout << "Enter number of nodes: ";
    cin >> n;
    vector<vector<pair<int,int>>> adj(n);
    for(int i = 0; i < n; i++){
        int nb;
        cout << "Enter number of adjacent nodes for node " << i << ": ";
        cin >> nb;
        for(int j = 0; j < nb; j++){
            int neighbour, weight;
            cout<<"Enter neighbour Node and weight :";
            cin >> neighbour >> weight;
            adj[i].push_back({neighbour, weight});
        }
    }
    int src;
    cout << "Enter source node: ";
    cin >> src;
    vector<int> dist(n, INT_MAX);
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
    dist[src] = 0;
    pq.push({0, src});
    while(!pq.empty()){
        int d = pq.top().first;
        int u = pq.top().second;
        pq.pop();
        if(d > dist[u]) continue;
        for(auto it : adj[u]){
            int v = it.first;
            int w = it.second;
            if(dist[u] + w < dist[v]){
                dist[v] =  dist[u] + w;
                pq.push({dist[v], v});
            }
        }
    }
    cout << "Shortest distances from source:"<<endl;
    for(int i = 0; i < n; i++){
        cout << "Node " << i << ": " << dist[i] << endl;
    }
}
//Prims algorithem and Kruskal Algorithem
// Given n cities labeled 1 to n and an array of connections[] where connections[i] = [xi, yi, costi] represent that 
// the cost of connecting city xi and city yi (bidirectional connection) is costi. The task is to find the minimum 
// cost to connect all the cities with at least one path between each pair. If it's impossible to connect all 
// the cities, return -1.
int solution_mst() {
    int n, m;
    cout << "Enter number of cities: ";
    cin >> n;
    cout << "Enter number of connections: ";
    cin >> m;
    vector<vector<pair<int, int>>> adj(n + 1);
    for (int i = 0; i < m; i++) {
        int x, y, cost;
        cout << "Enter connections (x y cost): ";
        cin >> x >> y >> cost;
        adj[x].push_back({y, cost});
        adj[y].push_back({x, cost});
    }
    // Min-heap: {cost, node, parent}
    priority_queue<tuple<int, int, int>,
                    vector<tuple<int, int, int>>,
                    greater<tuple<int, int, int>>> pq;

    vector<bool> visited(n + 1, false);
    vector<pair<int, int>> mstEdges;

    int totalCost = 0;
    pq.push({0, 1, -1});
    while (!pq.empty()) {
        auto [cost, node, parent] = pq.top();
        pq.pop();
        if (visited[node]){
            continue;
        }
        visited[node] = true;
        totalCost += cost;
        if (parent != -1) {
            mstEdges.push_back({parent, node});
        }
        for (auto &[next, edgeCost] : adj[node]) {
            if (!visited[next]) {
                pq.push({edgeCost, next, node});
            }
        }
    }
    for (int i = 1; i <= n; i++) {
        if (!visited[i]) {
            cout << "MST not possible"<<endl;
            return -1;
        }
    }
    cout << "Edges in the Minimum Spanning Tree: ";
    for (auto &edge : mstEdges) {
        cout << edge.first << " - " << edge.second << endl;
    }
    cout << "Total cost of MST: " << totalCost << endl;
    return totalCost;
}

// Disjoint Set Union (Union-Find)
class DSU {
    vector<int> parent, rankv;

public:
    DSU(int n) {
        parent.resize(n + 1);
        rankv.resize(n + 1, 0);
        for (int i = 1; i <= n; i++)
            parent[i] = i;
    }

    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]); 
        return parent[x];
    }

    bool unite(int x, int y) {
        int px = find(x);
        int py = find(y);

        if (px == py) return false;

        if (rankv[px] < rankv[py])
            parent[px] = py;
        else if (rankv[px] > rankv[py])
            parent[py] = px;
        else {
            parent[py] = px;
            rankv[px]++;
        }
        return true;
    }
};

int solution_mst_kruskal() {
    int n, m;
    cout << "Enter number of cities: ";
    cin >> n;
    cout << "Enter number of connections: ";
    cin >> m;
    vector<tuple<int, int, int>> edges;
    for (int i = 0; i < m; i++) {
        int x, y, cost;
        cout << "Enter connections (x y cost): ";
        cin >> x >> y >> cost;
        edges.push_back({cost, x, y});
    }
    sort(edges.begin(), edges.end());
    DSU dsu(n);
    vector<pair<int, int>> mstEdges;
    int totalCost = 0;
    for (auto &[cost, u, v] : edges) {
        if (dsu.unite(u, v)) {
            mstEdges.push_back({u, v});
            totalCost += cost;
        }
    }
    if (mstEdges.size() != n - 1) {
        cout << "MST not possible"<<endl;
        return -1;
    }
    cout << "Edges in the Minimum Spanning Tree:"<<endl;
    for (auto &e : mstEdges) {
        cout << e.first << " - " << e.second << endl;
    }
    cout << "Total cost of MST: " << totalCost << endl;
    return totalCost;
}
//sheduling problem
// Given two arrays, deadline[] and profit[], where deadline[i] is the last time unit by which the i-th job must be 
// completed, and profit[i] is the profit earned from completing it. Each job takes 1 unit time, and only one job
// can be scheduled at a time. A job earns profit only if finished within its deadline. Find the number of jobs 
// completed and maximum profit.
void solve(){
    int n;
    cout<<"Enter number of meetings :";
    cin>>n;
    vector<int> profit(n);
    vector<int> deadLine(n);
    for(int i=1;i<=n;i++){
        cout<<"Enter deadLine for job "<<i<<" :";
        cin>>deadLine[i-1];
        cout<<"Enter a profit for job "<<i<<" :";
        cin>>profit[i-1];
    }
    int cnt=0;
    int totalProfit=0;
    vector<pair<int,int>> jobs;
    for(int i=0;i<n;i++){
        jobs.push_back({profit[i],deadLine[i]});
    }
    sort(jobs.begin(), jobs.end(),greater<pair<int, int>>());
    vector<int> slot(n,0);
    for (int i = 0; i < n; i++) {
        int start = min(n, jobs[i].second) - 1;
        for (int j = start;j >= 0;j--) {
            if (slot[j] == 0) {
                slot[j] = 1;
                cnt++;
                totalProfit+= jobs[i].first;
                break;
            }
        }
    }
 cout<<"Number of jobs completed: "<<cnt<<endl;
 cout<<"Maximum profit obtain: "<<totalProfit;
}

int main(){
    int choice;
   
    cout<<"1. Selection Sort 2.Dijkstra 3)MST-prims Algo 4)MST-kruskal Algo 5)Job scheduling 6)exit";
    while(true){
          cout<<"Enter a choice :";
          cin>>choice;
          switch(choice){
            case 1:{
            int n;
            cout<<"Enter a size of array to be sort :";
            cin>>n;
            vector<int> v(n);
            for(int i=0;i<n;i++){
                cin>>v[i];
            }
            vector<int> ans=selection_sort(v);
            cout<<"Sorted Array :"<<endl;
            for(int i=0;i<n;i++){
                cout<<ans[i]<<" ";
            }
            cout<<endl;
            break;
        }
          case 2:{
            Dijkstras();
            break;
          }
          case 3:{
            int ans =solution_mst();
            break;
          }
          case 4:{
            int ans=solution_mst_kruskal();
            break;
          }
          case 5:{
            solve();
            break;
          }
          case 6:{
            break;
          }
          }
    }

}