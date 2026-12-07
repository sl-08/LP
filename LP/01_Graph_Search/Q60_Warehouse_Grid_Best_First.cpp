
#include<iostream>
#include<cmath>
using namespace std;

#define N 6

// 0 = Free cell, 1 = Obstacle
int grid[N][N] = {
    {0,0,0,1,0,0},
    {1,1,0,1,0,1},
    {0,0,0,0,0,0},
    {0,1,1,1,1,0},
    {0,0,0,0,0,0},
    {1,1,1,1,0,0}
};

int sr=0, sc=0, gr=5, gc=5;

int visited[N][N];
int parentR[N][N], parentC[N][N];

// Manhattan distance
int heuristic(int r,int c) {
    return abs(r-gr)+abs(c-gc);
}

// Check valid cell
bool valid(int r,int c) {
    return r>=0 && r<N &&
           c>=0 && c<N &&
           grid[r][c]==0;
}

// Print path
void printPath(int r,int c) {

    if(r==sr && c==sc) {
        cout<<"("<<r<<","<<c<<") ";
        return;
    }

    int pr=parentR[r][c];
    int pc=parentC[r][c];

    if(pr==-1) return;

    printPath(pr,pc);

    cout<<"("<<r<<","<<c<<") ";
}

// Display final grid
void printGrid() {

    char result[N][N];

    for(int i=0;i<N;i++) {
        for(int j=0;j<N;j++) {
            result[i][j] = grid[i][j] ? '#' : '.';
        }
    }

    int r=gr,c=gc;

    while(r!=sr || c!=sc) {

        result[r][c]='*';

        int pr=parentR[r][c];
        int pc=parentC[r][c];

        r=pr;
        c=pc;
    }

    result[sr][sc]='S';
    result[gr][gc]='G';

    cout<<"\nFinal Grid:\n";

    for(int i=0;i<N;i++) {
        for(int j=0;j<N;j++)
            cout<<result[i][j]<<" ";

        cout<<endl;
    }
}

// Best First Search
void bestFirst() {

    int openR[100],openC[100];
    int count=0;

    // Initialize arrays
    for(int i=0;i<N;i++) {
        for(int j=0;j<N;j++) {
            visited[i][j]=0;
            parentR[i][j]=-1;
            parentC[i][j]=-1;
        }
    }

    // Insert start
    openR[count]=sr;
    openC[count]=sc;
    count++;

    visited[sr][sc]=1;

    int dr[4]={-1,1,0,0};
    int dc[4]={0,0,-1,1};

    cout<<"Visited: ";

    while(count>0) {

        // Find minimum heuristic
        int best=0;

        for(int i=1;i<count;i++) {

            if(heuristic(openR[i],openC[i]) <
               heuristic(openR[best],openC[best]))
                best=i;
        }

        int r=openR[best];
        int c=openC[best];

        // Remove from OPEN
        count--;

        openR[best]=openR[count];
        openC[best]=openC[count];

        cout<<"("<<r<<","<<c<<") ";

        cout<<"\nSelected: ("<<r<<","<<c<<")"
            <<" h="<<heuristic(r,c)<<endl;

        // Check goal
        if(r==gr && c==gc) {

            cout<<"\nGoal Reached!\n";

            cout<<"Path: ";
            printPath(r,c);

            cout<<endl;

            printGrid();

            return;
        }

        // Explore four directions
        for(int k=0;k<4;k++) {

            int nr=r+dr[k];
            int nc=c+dc[k];

            if(valid(nr,nc) && !visited[nr][nc]) {

                visited[nr][nc]=1;

                parentR[nr][nc]=r;
                parentC[nr][nc]=c;

                openR[count]=nr;
                openC[count]=nc;
                count++;
            }
        }
    }

    cout<<"\nNo path found!\n";
}

int main() {

    cout<<"Warehouse Robot Navigation using Best First Search\n";

    bestFirst();

    return 0;
}