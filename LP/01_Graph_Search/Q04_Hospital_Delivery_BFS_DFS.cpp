
#include<iostream>
using namespace std;

#define N 6
#define MAX 20

// Stack for DFS
struct Stack {
    int arr[MAX];
    int top;

    Stack() {
        top = -1;
    }

    bool isEmpty() {
        return top == -1;
    }

    void push(int v) {
        arr[++top] = v;
    }

    int pop() {
        return arr[top--];
    }
};

// Hospital graph
int graph[N][N] = {
    {0,1,1,0,0,0},
    {1,0,0,1,1,0},
    {1,0,0,0,1,0},
    {0,1,0,0,0,1},
    {0,1,1,0,0,1},
    {0,0,0,1,1,0}
};

int visited[N], parent[N];

// Display final path
void printPath(int goal) {
    int path[N], count = 0;

    for(int v = goal; v != -1; v = parent[v])
        path[count++] = v;

    cout << "Route: ";

    for(int i = count-1; i >= 0; i--)
        cout << char('A' + path[i]) << " ";

    cout << endl;
}

// BFS using Queue
int BFS(int start, int goal) {

    for(int i = 0; i < N; i++) {
        visited[i] = 0;
        parent[i] = -1;
    }

    int q[MAX];
    int front = 0, rear = 0;
    int count = 0;

    visited[start] = 1;
    q[rear++] = start;

    cout << "\nBFS Visited: ";

    while(front < rear) {

        int node = q[front++];
        cout << char('A' + node) << " ";
        count++;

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

    if(visited[goal]) {
        printPath(goal);
    }
    else {
        cout << "\nDestination unreachable\n";
    }

    cout << "BFS Nodes Explored: " << count << endl;

    return count;
}

// DFS using Stack
int DFS(int start, int goal) {

    for(int i = 0; i < N; i++) {
        visited[i] = 0;
        parent[i] = -1;
    }

    Stack s;
    int count = 0;

    visited[start] = 1;
    s.push(start);

    cout << "\nDFS Visited: ";

    bool found = false;

    while(!s.isEmpty()) {

        int node = s.pop();

        cout << char('A' + node) << " ";
        count++;

        if(node == goal) {
            found = true;
            break;
        }

        for(int i = N-1; i >= 0; i--) {

            if(graph[node][i] == 1 && visited[i] == 0) {

                visited[i] = 1;
                parent[i] = node;
                s.push(i);
            }
        }
    }

    if(found) {
        printPath(goal);
    }
    else {
        cout << "\nDestination unreachable\n";
    }

    cout << "DFS Nodes Explored: " << count << endl;

    return count;
}

int main() {

    int start = 0;
    int goal = 5;

    cout << "Hospital Medicine Delivery System\n";

    int b = BFS(start, goal);
    int d = DFS(start, goal);

    cout << "\nComparison:\n";

    cout << "BFS explored: " << b << " nodes\n";
    cout << "DFS explored: " << d << " nodes\n";

    cout << "BFS guarantees shortest path in an unweighted graph.\n";
    cout << "DFS does not guarantee shortest path.\n";

    return 0;
}

/*
string names[N] = {
    "Pharmacy",
    "Corridor 1",
    "Reception",
    "Lift",
    "Ward",
    "Patient Room"
};
*/