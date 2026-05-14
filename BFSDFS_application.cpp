#include <bits/stdc++.h>
using namespace std;
//DFS 
// Given an m x n 2D binary grid grid which represents a map of '1's (land) and '0's (water), return the number of islands.
// An island is surrounded by water and is formed by connecting adjacent lands horizontally or vertically. 
//You may assume all four edges of the grid are all surrounded by water

void dfs(vector<vector<int>> &grid, int i, int j)
{
    if (i < 0 || i >= grid.size() || j < 0 || j >= grid[0].size() || grid[i][j] != 1)
    {
        return;
    }

    grid[i][j] = 0;    // mark as visited
    dfs(grid, i + 1, j); // down
    dfs(grid, i - 1, j); // up
    dfs(grid, i, j + 1); // right
    dfs(grid, i, j - 1); // left
}
int numIslands(vector<vector<int>> &grid)
{
    if (grid.empty() || grid[0].empty())
    {
        return 0;
    }

    int numIslands = 0;
    for (int i = 0; i < grid.size(); i++)
    {
        for (int j = 0; j < grid[0].size(); j++)
        {
            if (grid[i][j] == 1)
            {
                numIslands++;
                dfs(grid, i, j);
            }
        }
    }

    return numIslands;
}
//BFS :
// You are given an m x n grid where each cell can have one of three values:
// 0 representing an empty cell,
// 1 representing a fresh orange, or
// 2 representing a rotten orange.
// Every minute, any fresh orange that is 4-directionally adjacent to a rotten orange becomes rotten.
// Return the minimum number of minutes that must elapse until no cell has a fresh orange. If this is impossible, return -1.

int orangesRotting(vector<vector<int>>& grid) {
    int n = grid.size();
    int m = grid[0].size();
    queue<pair<int,int>> q;
    int fresh = 0;
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < m; j++) {
            if(grid[i][j] == 2)
                q.push({i, j});
            else if(grid[i][j] == 1)
                fresh++;
        }
    }
    if(fresh == 0) return 0;
    int time = 0;
    int dx[4] = {1, -1, 0, 0};
    int dy[4] = {0, 0, 1, -1};
    while(!q.empty()) {
        int sz = q.size();
        bool rotted = false;
        while(sz--) {
            auto [x, y] = q.front();
            q.pop();
            for(int d = 0; d < 4; d++) {
                int nx = x + dx[d];
                int ny = y + dy[d];
                if(nx >= 0 && ny >= 0 && nx < n && ny < m && grid[nx][ny] == 1) {
                    grid[nx][ny] = 2;
                    fresh--;
                    q.push({nx, ny});
                    rotted = true;
                }
            }
        }
        if(rotted) time++;
    }
    return (fresh == 0) ? time : -1;
}

void spreadRot(vector<vector<int>>& grid, int x, int y, int time,
                   vector<vector<int>>& vis) {
        
        int n = grid.size();
        int m = grid[0].size();

        // Boundary check
        if(x < 0 || y < 0 || x >= n || y >= m)
            return;

        // Only process fresh oranges
        if(grid[x][y] == 0)
            return;

        // If already visited in lesser/equal time
        if(vis[x][y] != -1 && vis[x][y] <= time)
            return;

        vis[x][y] = time;

        // Recursive calls in 4 directions
        spreadRot(grid, x + 1, y, time + 1, vis);
        spreadRot(grid, x - 1, y, time + 1, vis);
        spreadRot(grid, x, y + 1, time + 1, vis);
        spreadRot(grid, x, y - 1, time + 1, vis);
    }

int orangesRotting_recursive(vector<vector<int>>& grid) {
        
        int n = grid.size();
        int m = grid[0].size();

        vector<vector<int>> vis(n, vector<int>(m, -1));

        // Start DFS from all rotten oranges
        for(int i = 0; i < n; i++) {
            for(int j = 0; j < m; j++) {
                if(grid[i][j] == 2) {
                    spreadRot(grid, i, j, 0, vis);
                }
            }
        }

        int ans = 0;

        for(int i = 0; i < n; i++) {
            for(int j = 0; j < m; j++) {

                // Fresh orange never reached
                if(grid[i][j] == 1 && vis[i][j] == -1)
                    return -1;

                if(vis[i][j] != -1)
                    ans = max(ans, vis[i][j]);
            }
        }

        return ans;
    }

int main() {
    int choice ;
    while(true){
        cout<<"Enter choice 1) DFS application(Find Number of island) 2) BFS application(Minimum time to rotting orange) 3) Exit:";
        cin>> choice;
        switch (choice)
        {
        case 1:{
            int m,n;
            cout<<"Enter a number of rows :";
            cin>>m;
            cout<<"Enter a number of column :";
            cin>>n;
            vector<vector<int>> grid(m,vector<int>(n));
            cout<<"0 representing water \n 1 representing a land\n";
            for(int i=0;i<m;i++){
                for(int j=0;j<n;j++){
                    cout<<"Enter a "<<i << " row "<<j<<" column element ";
                    cin>>grid[i][j];
                }
            }
             cout << "Number of island: "<< numIslands(grid) << endl;
            break;
              
        }
        case 2:{
            int m,n;
            cout<<"Enter a number of rows :";
            cin>>m;
            cout<<"Enter a number of column :";
            cin>>n;
            vector<vector<int>> grid(m,vector<int>(n));
            cout<<"0 representing an empty cell \n 1 representing a fresh orange \n 2 representing a rotten orange";
            for(int i=0;i<m;i++){
                for(int j=0;j<n;j++){
                    cout<<"Enter a "<<i << " row "<<j<<" column element ";
                    cin>>grid[i][j];
                }
            }
            cout << "Minimum time to rot all oranges: "<< orangesRotting(grid) << endl;
            break;
        }
        case 3:
            return 0;
        default:
            break;
        }
    }
    return 0;
}
