
#include<iostream>
using namespace std;

#define N 6
#define MAX 20

// Stack structure for DFS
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

// Campus graph
int graph[N][N] = {
    {0,1,1,0,0,0},
    {1,0,0,1,1,0},
    {1,0,0,0,1,0},
    {0,1,0,0,0,1},
    {0,1,1,0,0,1},
    {0,0,0,1,1,0}
};

int visited[N], parent[N];

// Print evacuation path
void printPath(int goal) {
    int path[N], count = 0;

    for(int v = goal; v != -1; v = parent[v]) {
        path[count++] = v;
    }

    cout << "Evacuation Path: ";

    for(int i = count-1; i >= 0; i--) {
        cout << char('A' + path[i]) << " ";
    }

    cout << "\nPath Length: " << count-1 << " edges\n";
}

// BFS using Queue
void BFS(int start, int goal) {

    for(int i = 0; i < N; i++) {
        visited[i] = 0;
        parent[i] = -1;
    }

    int queue[MAX];
    int front = 0, rear = 0;

    visited[start] = 1;
    queue[rear++] = start;

    cout << "\nBFS Traversal: ";

    while(front < rear) {

        int node = queue[front++];

        cout << char('A' + node) << " -> ";

        if(node == goal)
            break;

        for(int i = 0; i < N; i++) {

            if(graph[node][i] == 1 && visited[i] == 0) {

                visited[i] = 1;
                parent[i] = node;
                queue[rear++] = i;
            }
        }
    }

    cout << "END\n";

    if(visited[goal])
        printPath(goal);
    else
        cout << "Destination unreachable\n";
}

// DFS using Stack
void DFS(int start, int goal) {

    for(int i = 0; i < N; i++) {
        visited[i] = 0;
        parent[i] = -1;
    }

    Stack s;

    visited[start] = 1;
    s.push(start);

    bool found = false;

    cout << "\nDFS Traversal: ";

    while(!s.isEmpty()) {

        int node = s.pop();

        cout << char('A' + node) << " -> ";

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

    cout << "END\n";

    if(found)
        printPath(goal);
    else
        cout << "Destination unreachable\n";
}

int main() {

    int start = 0;
    int goal = 5;

    cout << "Campus Evacuation Route Finder\n";

    BFS(start, goal);

    DFS(start, goal);

    cout << "\nComparison:\n";
    cout << "BFS guarantees shortest path in an unweighted graph.\n";
    cout << "DFS does not guarantee shortest path.\n";

    return 0;
}