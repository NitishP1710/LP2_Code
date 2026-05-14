#include <iostream>
#include <vector>
using namespace std;

bool isSafe(int row, int col, vector<vector<char>> &chess, int n) {
    for (int i = 0; i < row; i++) {
        if (chess[i][col] == 'Q')
            return false;
    }
    int i = row - 1;
    int j = col - 1;
    while (i >= 0 && j >= 0) {
        if (chess[i][j] == 'Q')
            return false;
        i--;
        j--;
    }
    i = row - 1;
    j = col + 1;
    while (i >= 0 && j < n) {
        if (chess[i][j] == 'Q')
            return false;
        i--;
        j++;
    }
    return true;
}
void printAns(vector<vector<char>> &chess, int n) {
    cout << "Chess Grid :" << endl;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cout << chess[i][j] << " ";
        }
        cout << endl;
    }
    cout << endl;
}
void solve(int row, int n, vector<vector<char>> &chess) {
    if (row == n) {
        printAns(chess, n);
        return;
    }
    for (int col = 0; col < n; col++) {
        if (isSafe(row, col, chess, n)) {
            chess[row][col] = 'Q';
            solve(row + 1, n, chess);
            chess[row][col] = '*';
        }
    }
}

int main() {
    int n;
    cout << "Enter number of queens: ";
    cin >> n;
    vector<vector<char>> chess(n, vector<char>(n, '*'));
    solve(0, n, chess);
    return 0;
}