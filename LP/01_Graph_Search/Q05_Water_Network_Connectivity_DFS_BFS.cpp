
#include<iostream>
using namespace std;

#define N 6
#define MAX 20

string names[N] = {
    "Reservoir",
    "Junction 1",
    "Junction 2",
    "Junction 3",
    "Junction 4",
    "Residential Area"
};

// Water supply network
int graph[N][N] = {
    {0,1,1,0,0,0},
    {1,0,0,1,1,0},
    {1,0,0,0,1,0},
    {0,1,0,0,0,1},
    {0,1,1,0,0,1},
    {0,0,0,1,1,0}
};

int visited[N], parent[N];

// Display path
void printPath(int goal) {

    int path[N], count = 0;

    for(int v = goal; v != -1; v = parent[v])
        path[count++] = v;

    cout << "Path: ";

    for(int i = count-1; i >= 0; i--)
        cout << names[path[i]] << " -> ";

    cout << "END\n";
}

// Display unreachable junctions
void unreachable() {

    cout << "Unreachable Junctions: ";

    bool found = false;

    for(int i = 0; i < N; i++) {
        if(!visited[i]) {
            cout << names[i] << " ";
            found = true;
        }
    }

    if(!found)
        cout << "None";

    cout << endl;
}

// BFS using Queue
void BFS(int start, int goal) {

    for(int i = 0; i < N; i++) {
        visited[i] = 0;
        parent[i] = -1;
    }

    int q[MAX], front = 0, rear = 0;

    visited[start] = 1;
    q[rear++] = start;

    cout << "\nBFS Visited: ";

    while(front < rear) {

        int node = q[front++];

        cout << names[node] << " -> ";

        if(node == goal)
            break;

        for(int i = 0; i < N; i++) {

            if(graph[node][i] == 1 && visited[i] == 0) {

                visited[i] = 1;
                parent[i] = node;
                q[rear++] = i;
            }
        }
    }

    cout << "END\n";

    if(visited[goal]) {
        cout << "Water Supply: Connected\n";
        printPath(goal);
    }
    else {
        cout << "Water Supply: Not Connected\n";
    }

    unreachable();
}

// DFS using Stack
void DFS(int start, int goal) {

    for(int i = 0; i < N; i++) {
        visited[i] = 0;
        parent[i] = -1;
    }

    int s[MAX], top = -1;

    visited[start] = 1;
    s[++top] = start;

    cout << "\nDFS Visited: ";

    while(top >= 0) {

        int node = s[top--];

        cout << names[node] << " -> ";

        if(node == goal)
            break;

        for(int i = N-1; i >= 0; i--) {

            if(graph[node][i] == 1 && visited[i] == 0) {

                visited[i] = 1;
                parent[i] = node;
                s[++top] = i;
            }
        }
    }

    cout << "END\n";

    if(visited[goal]) {
        cout << "Water Supply: Connected\n";
        printPath(goal);
    }
    else {
        cout << "Water Supply: Not Connected\n";
    }

    unreachable();
}

int main() {

    int start = 0;
    int goal = 5;

    cout << "Water Network Connectivity\n";

    BFS(start, goal);

    DFS(start, goal);

    return 0;
}