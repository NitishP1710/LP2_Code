#include <iostream>
#include <bits/stdc++.h>
using namespace std;

class Graph
{
    int n;
    vector<vector<int>> v;

public:
    Graph(int n)
    {
        this->n = n;
        v.resize(n);
    }
    void createAdajacentcy()
    {
        for (int i = 0; i < n; i++)
        {
            int p;
            cout << "Enter a number of adjacent Node: ";
            cin >> p;
            for (int j = 0; j < p; j++)
            {
                int node;
                cout << "Enter node: ";
                cin >> node;
                v[i].push_back(node);
                v[node].push_back(i);
            }
        }
    }

    vector<int> Bfs_traversal(int startNode)
    {
        vector<int> traversal;
        queue<int> q;
        vector<bool> visited(n, false);
        visited[startNode] = true;
        q.push(startNode);
        while (!q.empty())
        {
            int node = q.front();
            q.pop();
            traversal.push_back(node);
            for (int x : v[node])
            {
                if (!visited[x])
                {
                    visited[x] = true;
                    q.push(x);
                }
            }
        }
        return traversal;
    }
    void Bfs_traversal_recursivr(vector<int> &traversal, queue<int> &q, vector<bool> &visited)
    {
        if (q.empty())
        {
            return;
        }
        int startNode = q.front();
        q.pop();

        traversal.push_back(startNode);
        for (int x : v[startNode])
        {
            if (!visited[x])
            {
                visited[x] = true;
                q.push(x);
            }
        }
        Bfs_traversal_recursivr(traversal, q, visited);
    }

    vector<int> dfs(int startNode)
    {
        vector<bool> visited(n, false);
        stack<int> st;
        vector<int> traversal;
        visited[startNode] = true;
        st.push(startNode);
        while (!st.empty())
        {
            int node = st.top();
            st.pop();
            traversal.push_back(node);
            for (int i = v[node].size() - 1; i >= 0; i--)
            {
                int x = v[node][i];
                if (!visited[x])
                {
                    visited[x] = true;
                    st.push(x);
                }
            }
        }
        return traversal;
    }
    void dfs_recursive_util(int node, vector<bool> &visited, vector<int> &traversal)
    {
        visited[node] = true;
        traversal.push_back(node);

        for (int x : v[node])
        {
            if (!visited[x])
            {
                dfs_recursive_util(x, visited, traversal);
            }
        }
    }

    vector<int> dfs_recursive(int startNode)
    {
        vector<bool> visited(n, false);
        vector<int> traversal;

        dfs_recursive_util(startNode, visited, traversal);
        return traversal;
    }
};
int main()
{
    Graph g(8);
    g.createAdajacentcy();
    int startNode;
    cout << "Enter a startNode :" << endl;
    cin >> startNode;
    vector<int> traversal = g.Bfs_traversal(startNode);
    for (int i = 0; i < traversal.size(); i++)
    {
        cout << traversal[i] << " ";
    }
    cout << endl;
}