#include <iostream>
#include <queue>
using namespace std;

struct adj; //give a lil intro at the above so the compiler wont't get scared 
struct vertex 
{
    char data;
    vertex*next;
    adj*start; //works as head adj type for its neighbour list
    vertex(char d): data(d),next(nullptr),start(nullptr){}
};

struct adj
{
    int weight;
    vertex *refVertex;
    adj*next;
    adj(int x,vertex*v): weight(x),refVertex(v),next(nullptr){}
};


vertex* addVertex(vertex* head,char d){
    vertex* v=new vertex(d);
if(!head) {
return v ;
}
vertex*temp=head;
while(temp->next) temp=temp->next;
temp->next=v;
return head;
}

vertex *findVertex(vertex*head,char find){
    vertex *temp=head;
    while(temp){
        if(temp->data==find) return temp;
        temp=temp->next;
    }
    return nullptr;
}

void addEdge(vertex*head,char source, char dest,int w){
    vertex*d=findVertex(head,dest); //finding the source
    vertex*s=findVertex(head,source);  //finding the vertex
    if(!s||!d) {
        cout<<"Error! Vertex not found"; 
        return;
    }
    adj*edge=new adj(w,d);
    //head->next=edge; its wrong because thats for vertex head and not linking with the adj list
    if(!s->start) {
    //empty list new head
    //s->next=edge; again see that next is to point at the vertical list and not horizontal
    s->start=edge; //if this is the first edge insert
    }else{
    adj*temp=s->start; //else insert afterwards making a linked list
    while (temp->next)
        temp=temp->next;
    temp->next=edge;
    }
    

}
void addUndirectedEdge(vertex* head, char u, char v, int w) {
    addEdge(head, u, v, w);  // u → v
    addEdge(head, v, u, w);  // v → u
}
void printGraph(vertex *head){
    vertex*temp=head;
    while(temp){
        cout<<temp->data<<": ";
        adj*edge=temp->start;
        while(edge){
            cout<<"("<<edge->refVertex->data<<",w= "<<edge->weight<<")";
            edge=edge->next;
        }
        cout<<endl;
        temp=temp->next;
    }
}

bool visited[30];
void dfs(vertex* v) {
    if(!v) return;
    int index=v->data-'a'; //for ascii
    if(visited[index])
    return;
    visited [index]=true;
    cout<<v->data<<" ";
    adj*e=v->start;
    while(e){
        dfs(e->refVertex); //point to the edge's vertex and go there (2 double life analogy)
        e=e->next;
    }
    
}
/*void enQueue(vertex *v){
    //vertex *v=new vertex(value);
    vertex*temp=v;
    if(!v){
        temp=v;
    }
    temp=v->next;
}
vertex *deQueue(vertex *head){
    if(!head){
        cout<<"Queue is empty";
        return nullptr;
    }
    vertex*temp=head; //pointing to head
    head=head->next; //make the next node head
    temp->next=nullptr; //detach
    return temp;

}
    */
void bfs(vertex *head){
    for(int i=0; i<30;i++){
        visited[i]=false;
    }
    //the process from here *
    queue<vertex*>q;
    q.push(head); //push in the first element
    int index=head->data-'a';
    visited[index]=true; //push in means visited now
    while(!q.empty()){
        vertex *v=q.front(); //to store the elements getting popped so we can print them out for bfs
        q.pop();
        cout<<v->data<<" "; //ends here is for head
       
        //now start neighbour process a-> next (b)
         adj* e=v->start; //neighbour initialized
         while(e){  //do until neighbour exist
            int ind=e->refVertex->data-'a';
            if(!visited[ind]){
                visited[ind]=true;
                q.push(e->refVertex);
            }
            e=e->next;
         }
    }
    cout<<endl;
}
/*bool isCyclic(int v, int adj[],char c){
    if(c=='d'){
        int vis[v]={0};
        int pathVis[v]={0};
        for(int i=0; i<v;i++){
            if(!vis[i])
            if (dfs(i)==true)
                return true;
        }
    }
}
bool dfs(int node, int parent, int []adj){
    visited[node]=1;
    for(auto adjNode : adj[node]){
        if(!visited[adjNode]){
            if(dfs(adjNode,node,visited,adj)==true)
            return true;
        }else if(adjNode!=parent) return true;

    }
    return false;
}*/
int main(){
    int n,m,weight;
    char source,dest,choice;
    vertex* graph=nullptr;
    cout<<"Enter number of vertices: ";
    cin>>n;

    for(int i=0; i<n;i++){
        cout<<"Enter label (a,b): ";
        char label;
        cin>>label;
        graph=addVertex(graph,label);
    }
    cout<<"Enter number of edges: ";
    cin>>m;

    
    cout<<"Do you want undirected or directed graph? (u or d): ";
    cin>>choice;

    cout<<"Enter the source,destination and weight: ";
    for(int i=0;i<m;i++){
        //char source,dest;
        //int weight;
        cout<<"Source (starting point e.g A): ";
        cin>>source;
        cout<<" Destination (ending point e.g C): ";
        cin>>dest;
        cout<<" Weight (e.g 2): ";
        cin>>weight;
    
    if(choice=='u'){
        addUndirectedEdge(graph,source,dest,weight);
    }  else if(choice=='d'){
        addEdge(graph,source,dest,weight);
    }  else{
        cout<<"Invalid choice";
    }
}  
    printGraph(graph);
    cout<<"After dfs: ";
    dfs(graph);
    //printGraph(graph);

    cout<<"After bfs: ";
    bfs(graph);
}