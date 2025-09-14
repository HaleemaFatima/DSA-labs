#include <iostream>
#include <ctime>

using namespace std;

#define N 10
int maze[N][N];
int m,n;


struct neighbour
{
    int r,c;
    neighbour*next;
};
//direction for 8 way movement (working done on rough paper)
int dx[8]={-1,-1,-1,0,0,1,1,1};
int dy[8]={-1,0,1,-1,1,-1,0,1};
neighbour*adj[N][N];
bool visited[N][N];

void setMaze(){
    srand((unsigned)time(nullptr));
    for(int i=0;i<n;i++)
        for(int j=0; j<m;j++)
            maze[i][j]=rand()%2; //print 0 and 1
        maze[0][0]=0; //setting the opening as 0 to enter
        maze[n-1][m-1]=0; //setting the closing as 0 to enter
}

void printMaze(){   
    for(int i=0;i<n;i++){
    for(int j=0; j<m;j++)
    cout<<maze[i][j]<<" ";
    cout<<endl;
    }
    cout<<endl;
}

//building adjacency list
void buildAdjList(){
    for (int i=0; i<n;i++){
        for(int j=0; j<m;j++){
            adj[i][j]=nullptr; //setting adj as null
            if(maze[i][j]==0){ //if the path is opened enter
                for(int d=0;d<8;d++){ //loop for path array 
                    int ni=i+dx[d]; //for horizontal path (rows)
                    int nj=j+dy[d]; //for vertical path (col)
                    if(ni>=0 && ni<n && nj>=0 && nj<m && maze[ni][nj]==0){
                        neighbour*node=new neighbour(); //finding neighbour node (edges)
                        node->r=ni; //row path
                        node->c=nj; //column path
                        node->next=adj[i][j]; //linking
                        adj[i][j]=node;
                    }

                }
                
            }
        }
    }
}
void printAdjList(){
    cout<<"Adj list: "<<endl;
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
//getting bfs
void bfs(){
    for(int i=0; i<n;i++){
        for(int j=0; j<m;j++){
            visited [i][j]=false;
            int qx[N],qy[N]; //setting queues for adj list
            int front=0, rear=0; //setting front and rear index
            qx[rear]=0, qy[rear]=0; //entering the 0 values in the queue (as 0,0)
            visited[0][0]=true; // setting first node as true cuz we entered the maze
            rear++; //increment the rear 
            cout<<"BFS order: ";
            while(front<rear){
                int x=qx[front]; //x is now the front value of queue (row)
                int y=qy[front]; //y is now the front value of queue (col)
                front++; //increment front to meet the condition
            
            cout<<"("<<x<<","<<y<<")"; //print bfs
            }

            for(neighbour*p=adj[i][j];p;p->next){ //traverse along the edges
                //rows and columns for neighbour
                if(!visited[p->r][p->c]){ //if neighbour visited
                visited[p->r][p->c]=true; //mark true
                qx[rear]=p->r; //insert the row value in the end of queue
                qy[rear]=p->c; //insert col value in the end of queue
                rear++; //increment rear
            }
        }
    }
}
}
int main() {
    cout << "Enter rows and columns: ";
    cin >> n >> m;


    setMaze();

    cout << "Maze: "<<endl;
    for (int i = 0; i < n; ++i) {
      for (int j = 0; j < m; ++j)
        cout << maze[i][j] << ' ';
      cout << endl;
    }
    cout << endl;

    buildAdjList();
    printAdjList();
    bfs();

    return 0;
}