#include <iostream>
#include <queue>
using namespace std;

#define N 5 
int matrix[N][N] = {0};

void create(char choice) {
  if (choice == 'd') {
    for (int i = 0; i < 3; i++) {
      for (int j = 0; j < 3; j++) {
        cout << "Enter edge  from " << i << " to " << j << ": ";
        cin >> matrix[i][j];
      }
    }
  }
  else if (choice == 'u') {
    for (int i = 0; i < 3; i++) {
      for (int j = 0; j < 3; j++) {
        cout << "Enter edge  between " << i << " and " << j << ": ";
        cin >> matrix[i][j];
        matrix[j][i] = matrix[i][j];
      }
    }
  }
  else {
    cout << "Invalid choice";
  }
}

void printMatrix() {
  cout << "\nAdjacency Matrix:\n";
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      cout << matrix[i][j] << ' ';
    }
    cout << '\n';
  }
}

int findDegree(char choice, int vertex) {
  if (choice == 'd') {
    int inDeg = 0, outDeg = 0;
    for (int j = 0; j < 3; j++)
      outDeg += matrix[vertex][j];
    for (int i = 0; i < 3; i++)
      inDeg += matrix[i][vertex];
    return inDeg + outDeg;
  }
  else if (choice == 'u') {
    int deg = 0;
    for (int j = 0; j < 3; j++)
      deg += matrix[vertex][j];
    return deg;
  }
  cout << "Invalid graph type\n";
  return -1;
}

void bfs(int matrix[N][N],int start){
  bool visited[N]={false};
  queue<int>q; //working with built in queue
  visited[start]=true; //setting the start node as visited
  q.push(start); //push in the first vertice in the queue
  while(!q.empty()){
    int u=q.front(); //the first element that we just pushed in gets save
    q.pop(); //pop that as we have been through it
    cout<<u<<" ";
    
    for(int v=0;v<3;v++){
      if(matrix[u][v]==1 &&!visited[v]){
        visited[v]=true;
        q.push(v);
      }
    }
  }

}
void dfs(int matrix[N][N],int u, bool visited[N]){
  visited[u]=true;
  cout<<u<<" ";

  for(int v=0;v<3;v++){
    if(matrix[u][v]==1 &&!visited[v])
    dfs(matrix,v,visited);
  }
}

int main() {
  int option;
  char choice;
  do {
    cout << "\n====== MATRIX PROGRAM ======\n"
         << "1. Create matrix"<<endl
         << "2. Print matrix\n"
         << "3. Find degree of a vertex"<<endl
         << "4. Find bfs"<<endl
         << "5. Find dfs"<<endl
         << "6. Exit"<<endl
         << "Enter choice: ";
    cin >> option;

    switch (option) {
      case 1:
        cout << "Directed or undirected? (d/u): ";
        cin >> choice;
        create(choice);
        break;

      case 2:
        printMatrix();
        break;

      case 3: {
        cout << "Directed or undirected? (d/u): ";
        cin >> choice;
        int v;
        cout << "Vertex index (0–2): ";
        cin >> v;
        if (v < 0 || v > 2) {
          cout << "Invalid vertex. Must be 0,1,2.\n";
          break;
        }
        int deg = findDegree(choice, v);
        if (deg >= 0)
          cout << "Degree of vertex " << v << " is " << deg << endl;
        break;
      }
      case 4:{
        cout<<"BFS for graph"<<endl;
        int start;
        cout<<"Enter start: ";
        cin>>start;
        bfs(matrix,start);
        break;
      }
      case 5:{
        bool visited[N]={false};
        cout<<"DFS for graph"<<endl;
        int u; //works as start here
        cout<<"Enter the start point: ";
        cin>>u;
        dfs(matrix,u,visited);
        break;
      }

      case 6:
        cout << "see ya";
        return 0;

      default:
        cout << "Invalid option. Try again"<<endl;
    }
  } while (true);

  return 0;
}
