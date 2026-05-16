#include <bits/stdc++.h>
using namespace std;

bool helper(int row,int col,int n,vector<vector<int>> grid){
    if(col==0) return true;

    for(int j=0;j<col;j++)
        if(grid[row][j]) return false;

    for(int i=row-1,j=col-1;i>=0 && j>=0;i--,j--)
        if(grid[i][j]) return false;

    for(int i=row+1,j=col-1;i<n && j>=0;i++,j--)
        if(grid[i][j]) return false;

    return true;
}

void placeQueens(int col,int n,vector<vector<int>> grid,vector<vector<int>>& result){
    if(col==n){
        for(int i=0;i<n;i++)
            for(int j=0;j<n;j++)
                result[i][j] = grid[i][j];

        return;
    }

    for(int i=0;i<n;i++){
        if(helper(i,col,n,grid)){
            grid[i][col] = 1;
            placeQueens(col+1,n,grid,result);
            grid[i][col] = 0;
        }
    }
}

void nq(){
    int n;
    cout<<"Enter size of grid: ";
    cin>>n;

    vector<vector<int>> grid(n,vector<int>(n,0));
    vector<vector<int>> result(n,vector<int>(n,0));

    placeQueens(0,n,grid,result);

    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            cout<<result[i][j]<<" ";
        }
        cout<<endl;
    }    
    
}

int main(){
    int choice;
    do {
        cout << "\n===========================================\n";
        cout << "                Backtracking\n";
        cout << "===========================================\n";
        cout << "1. N-Queens Problem\n";
        cout << "2. Exit\n";
        cout << "Enter Choice: ";
        cin >> choice;

        switch (choice) {
            case 1: nq(); break;
        }
    } while (choice != 2);
    return 0;
}