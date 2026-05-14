#include <bits/stdc++.h>
using namespace std;

bool isSafe(int v, vector<vector<int>> &graph, vector<int> &color, int c, int n)
{
    for (int i = 0; i < n; i++) {
        if (graph[v][i] == 1 && color[i] == c)
            return false;
    }
    return true;
}

bool solve(vector<vector<int>> &graph, int m, vector<int> &color, int v, int n)
{
    if (v == n)
        return true;
    for (int c = 1; c <= m; c++) {
        if (isSafe(v, graph, color, c, n)) {
            color[v] = c;              
            if (solve(graph, m, color, v + 1, n))
                return true;
            color[v] = 0;             
        }
    }
    return false;
}

void printSolution(vector<int> &color, int n)
{
    cout << "Solution Exists. Assigned colors are:\n";
    for (int i = 0; i < n; i++)
        cout << "Vertex " << i << " -> Color " << color[i] << endl;
}

bool graphColoring(vector<vector<int>> &graph, int m, int n)
{
    vector<int> color(n, 0);

    if (!solve(graph, m, color, 0, n)) {
        cout << "Solution does not exist\n";
        return false;
    }

    printSolution(color, n);
    return true;
}

int main()
{
    int n;
    cout << "Enter number of vertices: ";
    cin >> n;

    vector<vector<int>> graph(n, vector<int>(n));
    cout << "Enter adjacency matrix (0 = no edge, 1 = edge)\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cout << "Edge between " << i << " and " << j << ": ";
            cin >> graph[i][j];
        }
    }

    int m;
    cout << "Enter number of colors: ";
    cin >> m;

    graphColoring(graph, m, n);
    return 0;
}