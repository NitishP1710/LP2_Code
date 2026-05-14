//Assignment 2
#include <bits/stdc++.h>
using namespace std;

bool isReach(vector<vector<int>> &initial ,vector<vector<int>> &goal){
    for(int i=0;i<3;i++){
        for(int j=0;j<3;j++){
            if(initial[i][j]!=goal[i][j]){
                return false;
            }
        }
    }
    return true;
}

int count_heuristic(vector<vector<int>> &initial ,vector<vector<int>> &goal){
    int cnt=0;
    for(int i=0;i<3;i++){
        for(int j=0;j<3;j++){
            if(initial[i][j]!=0 && initial[i][j]==goal[i][j]){
                cnt++;
            }
        }
    }
    return 8 - cnt; 
}

int dx[]={1,0,-1,0};
int dy[]={0,1,0,-1};

string encode(vector<vector<int>> &mat){
    string s="";
    for(int i=0;i<3;i++)
        for(int j=0;j<3;j++)
            s+=char(mat[i][j]+'0');
    return s;
}
unordered_set<string> visited_BFS;// maintian visited state
int solve_puzzle_BFS(vector<vector<int>> &initial ,vector<vector<int>> &goal){
    queue<pair<vector<vector<int>>,int>> q; //{current_state, number_of_steps}
     

    q.push({initial,0});
    visited_BFS.insert(encode(initial));

    while(!q.empty()){
        auto cur=q.front(); q.pop();
        auto mat=cur.first;
        int steps=cur.second;

        if(isReach(mat,goal)) return steps;

        int x,y;
        for(int i=0;i<3;i++){
            for(int j=0;j<3;j++){
                if(mat[i][j]==0){
                     x=i;
                     y=j;
                 }
            }
        }

        for(int d=0;d<4;d++){
            int nx=x+dx[d];
            int ny=y+dy[d];
            if(nx>=0 && ny>=0 && nx<3 && ny<3){
                auto next=mat;
                swap(next[x][y],next[nx][ny]);
                string code=encode(next);
                if(!visited_BFS.count(code)){
                    visited_BFS.insert(code);
                    q.push({next,steps+1});
                }
            }
        }
    }
    return -1;
}
unordered_set<string> visited_A_Star;
int solve_puzzle_A_star(vector<vector<int>> &initial,vector<vector<int>> &goal){
    priority_queue<pair<int,pair<int,vector<vector<int>>>>,
                   vector<pair<int,pair<int,vector<vector<int>>>>>,
                   greater<>> pq;//{toatal_cost,number_of_moves_so_far,cuirrent_state}  toal_cost=number_of_moves_so_far + h

    

    int h=count_heuristic(initial,goal);
    pq.push({h,{0,initial}});
    visited_A_Star.insert(encode(initial));

    while(!pq.empty()){
        auto cur=pq.top(); pq.pop();
        int f=cur.first;//toal_cost=number_of_moves_so_far + h
        int g=cur.second.first; //number_of_moves_so_far
        auto mat=cur.second.second; //current state

        if(isReach(mat,goal)) return g;

        int x,y;
        for(int i=0;i<3;i++){
            for(int j=0;j<3;j++){
                if(mat[i][j]==0){ 
                  x=i;
                  y=j;
                 }
            }
        }

        for(int d=0;d<4;d++){
            int nx=x+dx[d];
            int ny=y+dy[d];
            if(nx>=0 && ny>=0 && nx<3 && ny<3){
                auto next=mat;
                swap(next[x][y],next[nx][ny]);
                string code=encode(next);
                if(!visited_A_Star.count(code)){
                    visited_A_Star.insert(code);
                    int nh=count_heuristic(next,goal);
                    pq.push({g+1+nh,{g+1,next}});
                }
            }
        }
    }
    return -1;
}

int main()
{
    vector<vector<int>> initial(3, vector<int>(3));
    vector<vector<int>> goal(3, vector<int>(3));

    cout << "Enter a initial state (0 for blank state):";
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            cin >> initial[i][j];

    cout << "Enter a goal state(0 for blank state) :";
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            cin >> goal[i][j];

    int steps=solve_puzzle_BFS(initial,goal);
    if(steps==-1){
        cout<<"Goal state is not reachable"<<endl;
    }
    else{
        cout<<"Number of steps required (BFS): "<<steps<<endl;
        cout<<"State visited in BFS"<<endl;
        for(auto state: visited_BFS){
            cout<<state<<" , ";
        }
        cout<<endl;
    }

    int steps2=solve_puzzle_A_star(initial,goal);
    if(steps2==-1){
        cout<<"Goal state is not reachable"<<endl;
    }
    else{
        cout<<"Number of steps required (A*): "<<steps2<<endl;
        cout<<"State visited in A star"<<endl;
        for(auto state: visited_A_Star){
            cout<<state<<" , ";
        }
        cout<<endl;
    }
}
