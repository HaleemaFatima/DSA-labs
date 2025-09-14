
#include <iostream>
#include <algorithm>
using namespace std;

#define MAX 100

// this struct stores info of a single edge
struct Edge {
    int src;
    int dest;
    int weight;
};

Edge edges[MAX]; // all edges in the graph
int parent[MAX]; // for union-find
int rankSet[MAX]; // to keep union-find efficient

// finds the parent of a node
int findSet(int node) {
    if (parent[node] != node) {
        parent[node] = findSet(parent[node]); // path compression
    }
    return parent[node];
}

// joins two sets
void unionSet(int u, int v) {
    int pu = findSet(u);
    int pv = findSet(v);

    if (pu == pv) return; // already connected

    if (rankSet[pu] < rankSet[pv]) {
        parent[pu] = pv;
    } else if (rankSet[pu] > rankSet[pv]) {
        parent[pv] = pu;
    } else {
        parent[pv] = pu;
        rankSet[pu]++;
    }
}

// used to sort edges by weight
bool compareEdge(Edge a, Edge b) {
    return a.weight < b.weight;
}

int main() {
    int V, E;
    cout << "How many vertices and edges? ";
    cin >> V >> E;

    cout << "Enter edges like: from to weight\n";
    for (int i = 0; i < E; i++) {
        cin >> edges[i].src >> edges[i].dest >> edges[i].weight;
    }

    // sort edges in increasing order
    sort(edges, edges + E, compareEdge);

    // initialize union-find
    for (int i = 0; i < V; i++) {
        parent[i] = i;
        rankSet[i] = 0;
    }

    int mstWeight = 0; // total cost
    int edgeCount = 0; // how many edges added to MST
    int i = 0;          // index for edges

    cout << "\nMST edges picked:\n";
    while (edgeCount < V - 1) {
        int u = edges[i].src;
        int v = edges[i].dest;
        int w = edges[i].weight;

        // check if u and v are in different sets
        if (findSet(u) != findSet(v)) {
            cout<<u<<"--"<<v<<"(cost: " << w << ")\n";
            unionSet(u, v);
            mstWeight += w;
            edgeCount++;
        }

        i++; // next edge
    }

    cout << "Total weight of MST = " << mstWeight << "\n";

    return 0;
}
