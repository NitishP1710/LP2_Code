#include <bits/stdc++.h>
using namespace std;

typedef pair<int,int> Pair;

const int N = 10;
vector<vector<int>> grid(N, vector<int>(N, 1));

void addBlocks() {
    cout << "Enter x y coordinates (0-9) of blockage (-1 to exit)\n";
    int x, y;
    while (true) {
        cout << ">> ";
        cin >> x;
        if (x == -1) break;
        cin >> y;
        if (x >= 0 && x < N && y >= 0 && y < N)
            grid[x][y] = 0;
    }
}

void showGrid(Pair src,Pair dest,bool hasSD) {
    cout << "\n-------------------\n";
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if(hasSD && src.first==i && src.second==j){
                cout<<"S ";
                continue;
            }

            if(hasSD && dest.first==i && dest.second==j){
                cout<<"D ";
                continue;
            }

            if (grid[i][j] == 1) cout << ". ";
            else cout << "# ";
        }
        cout << endl;
    }
    cout << "-------------------\n";
}

bool inRange(Pair p) {
    return p.first >= 0 && p.first < N &&
           p.second >= 0 && p.second < N;
}

bool isUnblocked(Pair p) {
    return grid[p.first][p.second] == 1;
}

bool isGoal(Pair a, Pair b) {
    return a == b;
}


double h(Pair a, Pair b) {
    return sqrt((a.first - b.first) * (a.first - b.first) +
                (a.second - b.second) * (a.second - b.second));
}


struct Node {
    int x, y;
    double f, g;
};

struct Compare {
    bool operator()(Node const& a, Node const& b) {
        return a.f > b.f;
    }
};

vector<Pair> aStarSearch(Pair start, Pair goal) {
    priority_queue<Node, vector<Node>, Compare> open;
    map<Pair, double> gCost;
    map<Pair, Pair> parent;
    set<Pair> closed;

    open.push({start.first, start.second, h(start, goal), 0});
    gCost[start] = 0;

    vector<Pair> directions = {
        {1,0},{-1,0},{0,1},{0,-1},
        {1,1},{1,-1},{-1,1},{-1,-1}
    };

    while (!open.empty()) {
        Node curr = open.top();
        open.pop();

        Pair current = {curr.x, curr.y};

        if (closed.count(current)) continue;
        closed.insert(current);

        if (isGoal(current, goal)) {
            vector<Pair> path;
            while (current != start) {
                path.push_back(current);
                current = parent[current];
            }
            path.push_back(start);
            reverse(path.begin(), path.end());
            return path;
        }

        for (auto d : directions) {
            Pair next = {current.first + d.first,
                         current.second + d.second};

            if (!inRange(next) || !isUnblocked(next) || closed.count(next))
                continue;

            double newG = gCost[current] + 1;

            if (!gCost.count(next) || newG < gCost[next]) {
                gCost[next] = newG;
                parent[next] = current;
                double f = newG + h(next, goal);
                open.push({next.first, next.second, f, newG});
            }
        }
    }
    return {};
}

void printPath(const vector<Pair>& path) {
    if (path.empty()) {
        cout << "No path found.\n";
        return;
    }
    cout << "\nPath:\n";
    for (auto p : path)
        cout << "(" << p.first << "," << p.second << ") ";
    cout << endl;

    cout<<">> Cost of Path: "<<path.size()-1;
}

void menuDriven() {
    int choice;
    Pair src,dest;
    bool hasSD = false;
    do {
        cout << "\n========================================\n";
        cout << "        A* Pathfinding (10x10 Grid)\n";
        cout << "========================================\n";
        cout << "1. Add blocks\n";
        cout << "2. Add Source & Destination\n";
        cout << "3. Show grid\n";
        cout << "4. Start A* search\n";
        cout << "5. Exit\n";
        cout << "----------------------------------------\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                addBlocks();
                break;

            case 2: {
                cout << "Enter source (x y): ";
                cin >> src.first >> src.second;
                cout << "Enter destination (x y): ";
                cin >> dest.first >> dest.second;

                if (!inRange(src) || !inRange(dest) ||
                    !isUnblocked(src) || !isUnblocked(dest)) {
                    cout << "Invalid source or destination.\n";
                    hasSD = false;
                    break;
                }
                else hasSD = true;
            }
                break;

            case 3:
                showGrid(src,dest,hasSD);
                break;

            case 4: {
                if (!hasSD) {
                    cout << "Please set source and destination first.\n";
                    break;
                }
                vector<Pair> path = aStarSearch(src, dest);
                printPath(path);
            }
                break;

            case 5:
                cout << "Exiting program.\n";
                break;

            default:
                cout << "Invalid choice.\n";
        }

    } while (choice != 5);
}

int main() {
    menuDriven();
    return 0;
}