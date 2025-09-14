#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

#define MAX 50
int  n,m;
int maze [MAX][MAX];

struct neighbour
{
    int r,c;
    neighbour*next;
};
//direction for 8 way movement
int dx[8]={-1,-1,-1,0,0,1,1,1};
int dy[8]={-1,0,1,-1,1,-1,0,1};
neighbour*adj[MAX][MAX];
bool visited[MAX][MAX];


void setMaze(){
    srand((unsigned)time(nullptr));
    for(int i=0;i<n;i++)
        for(int j=0; j<m;j++)
            maze[i][j]=rand()%2;
        maze[0][0]=0;
        maze[n-1][m-1]=0; 
}

void printMaze(){   
    for(int i=0;i<n;i++){
    for(int j=0; j<m;j++)
    cout<<maze[i][j]<<" ";
    cout<<endl;
    }
    cout<<endl;
}
void buildAdjList(){
    for (int i=0; i<n;i++){
        for(int j=0; j<m;j++){
            adj[i][j]=nullptr; //setting adj as null
            if(maze[i][j]==0){ //if the path is opened 
                for(int d=0;d<8;d++){ //loop for path array 
                    int ni=i+dx[d]; //for horizontal path (rows)
                    int nj=j+dy[d]; //for vertical path (col)
                    if(ni>=0 && ni<n && nj>=0 && nj<m && maze[ni][nj]==0){
                        neighbour*node=new neighbour();
                        node->r=ni; //row path
                        node->c=nj; //column path
                        node->next=adj[i][j];
                        adj[i][j]=node;
                    }

                }
                
            }
        }
    }
}
void printAdjList(){
    cout<<"Adj list: \n";
    for (int i=0; i<n; i++){
        for(int j=0; j<m;j++){
            if(!adj[i][j]) continue;
            cout<<"("<<i<<","<<j<<"): ";
            for(neighbour*p=adj[i][j];p;p=p->next){
                cout<<"("<<p->r<<","<<p->c<<")";
            }
            cout<<endl;
        }
    }
    cout<<endl;
}

void bfs(){
    for (int i=0; i<n; i++)
        for(int j=0; j<m;j++)
        visited[i][j]=false;

        //two queue arrays
    int qx[MAX],qy[MAX]; //keep the track of horizontal and vertical rows 
    int front=0; int rear=0;
    
    //enqueue happening
    qx[rear]=0; qy[rear]=0; rear++;
    visited[0][0]=true;

    cout<<"BFS order: "<<endl;
    while(front<rear){
        int x=qx[front];
        int y=qy[front];
        front++;

        cout<<"("<<x<<","<<y<<")"<<endl;


        for(neighbour*p=adj[x][y];p;p=p->next){
            int nx=p->r, ny=p->c; //rows and columns for neighbour
            if(!visited[nx][ny]){
                visited[nx][ny]=true;
                qx[rear]=nx;
                qy[rear]=ny;
                rear++;
            }
        }
    }
    
}

int main() {
    cout << "Enter rows and columns (max " << MAX << "): ";
    cin >> n >> m;
    if (n < 1 || n > MAX || m < 1 || m > MAX) {
        cout << "Invalid dimensions.\n";
        return 0;
    }

    setMaze();

    // (optional) print the maze
    cout << "\nMaze:\n";
    for (int i = 0; i < n; ++i) {
      for (int j = 0; j < m; ++j)
        cout << maze[i][j] << ' ';
      cout << '\n';
    }
    cout << '\n';

    buildAdjList();
    printAdjList();
    bfs();

    return 0;
}
