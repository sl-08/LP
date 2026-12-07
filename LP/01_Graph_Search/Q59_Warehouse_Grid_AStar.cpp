
#include<iostream>
#include<cmath>
using namespace std;

#define N 6
#define INF 9999

// 0 = Free, 1 = Obstacle
int grid[N][N] = {
    {0,0,0,1,0,0},
    {1,1,0,1,0,1},
    {0,0,0,0,0,0},
    {0,1,1,1,1,0},
    {0,0,0,0,0,0},
    {1,1,1,1,0,0}
};

int sr=0, sc=0, gr=5, gc=5;

int g[N][N], parentR[N][N], parentC[N][N];

int openR[100], openC[100], openCount=0;

int closed[N][N]={0}, inOpen[N][N]={0};

int heuristic(int r,int c) {
    return abs(r-gr)+abs(c-gc);
}

bool valid(int r,int c) {
    return r>=0 && r<N && c>=0 && c<N && grid[r][c]==0;
}

void addOpen(int r,int c) {
    openR[openCount]=r;
    openC[openCount]=c;
    openCount++;
    inOpen[r][c]=1;
}

// Display OPEN and CLOSED
void display() {

    cout<<"OPEN: ";

    for(int i=0;i<openCount;i++) {
        int r=openR[i], c=openC[i];

        cout<<"("<<r<<","<<c<<")"
            <<"["<<g[r][c]+heuristic(r,c)<<"] ";
    }

    cout<<"\nCLOSED: ";

    for(int i=0;i<N;i++) {
        for(int j=0;j<N;j++) {
            if(closed[i][j])
                cout<<"("<<i<<","<<j<<") ";
        }
    }

    cout<<"\n\n";
}

// Print final path
void printPath(int r,int c) {

    if(r==sr && c==sc) {
        cout<<"("<<r<<","<<c<<") ";
        return;
    }

    int pr=parentR[r][c];
    int pc=parentC[r][c];

    if(pr==-1)
        return;

    printPath(pr,pc);

    cout<<"("<<r<<","<<c<<") ";
}

// Display grid with path
void printGrid() {

    char result[N][N];

    for(int i=0;i<N;i++) {
        for(int j=0;j<N;j++) {
            result[i][j] = grid[i][j] ? '#' : '.';
        }
    }

    int r=gr, c=gc;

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
        for(int j=0;j<N;j++) {
            cout<<result[i][j]<<" ";
        }
        cout<<endl;
    }
}

// A* Search
void searchPath() {

    for(int i=0;i<N;i++) {
        for(int j=0;j<N;j++) {

            g[i][j]=INF;

            parentR[i][j]=-1;
            parentC[i][j]=-1;

            closed[i][j]=0;
            inOpen[i][j]=0;
        }
    }

    openCount=0;

    g[sr][sc]=0;

    addOpen(sr,sc);

    int dr[4]={-1,1,0,0};
    int dc[4]={0,0,-1,1};

    while(openCount>0) {

        // Find minimum f value
        int best=0;

        for(int i=1;i<openCount;i++) {

            int fi=g[openR[i]][openC[i]]
                  +heuristic(openR[i],openC[i]);

            int fb=g[openR[best]][openC[best]]
                  +heuristic(openR[best],openC[best]);

            if(fi<fb)
                best=i;
        }

        int r=openR[best];
        int c=openC[best];

        // Remove from OPEN
        openCount--;

        openR[best]=openR[openCount];
        openC[best]=openC[openCount];

        inOpen[r][c]=0;

        // Add to CLOSED
        closed[r][c]=1;

        cout<<"Selected: ("<<r<<","<<c<<")"<<endl;

        // Check goal
        if(r==gr && c==gc) {

            display();

            cout<<"Goal Reached!\n";

            cout<<"Optimal Path: ";
            printPath(r,c);

            cout<<"\nTotal Cost: "<<g[r][c]<<endl;

            printGrid();

            return;
        }

        // Check four directions
        for(int k=0;k<4;k++) {

            int nr=r+dr[k];
            int nc=c+dc[k];

            if(!valid(nr,nc) || closed[nr][nc])
                continue;

            int newG=g[r][c]+1;

            if(newG<g[nr][nc]) {

                g[nr][nc]=newG;

                parentR[nr][nc]=r;
                parentC[nr][nc]=c;

                if(!inOpen[nr][nc])
                    addOpen(nr,nc);
            }
        }

        display();
    }

    cout<<"No path found!\n";
}

int main() {

    cout<<"Warehouse Robot Navigation using A* Search\n";

    searchPath();

    return 0;
}