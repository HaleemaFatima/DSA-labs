#include <iostream>
using namespace std;

struct Node
{
    int data;
    Node* prev;
    Node*next;
    Node(int x):data(x),prev(nullptr),next(nullptr){}
};
Node* buildTree(Node* node,int v) {
    if (!node) {
        return node;
    }
    //node = new Node(v);
    node->prev=buildTree(node->prev,v);
    node->next=buildTree(node->next,v);
    return node;
}


void InOrder(Node* node){
    if(!node) return;
    if(node!=NULL){
        InOrder(node->prev);
        cout<<node->data<<" ";
        InOrder(node->next);
    }
  //  return node;
}
Node *convert(Node*node){
    if(!node) return nullptr;
    Node* dll=new Node(node->data);
   // dll->prev=nullptr;
    //Node*curr=dll;
    dll->next=convert(node->next);
    //dll->next->prev=convert(dll);
    if (dll->next) dll->next->prev = dll;

    return dll;
}
void printDll(Node* head) {
    Node* curr = head;
    while (curr != nullptr) {
        cout << curr->data << " ";
        curr = curr->next;
    }
    cout << endl;
}
int main(){
    int size;
    cout<<"Enter size of the tree: ";
    cin>>size;
    int value;
    cout<<"Enter the root value: ";
    cin>>value;
    Node* tree=new Node(value);

    for(int i=1; i<size;i++){
        cout<<"Enter element at "<<i<<": ";
        cin>>value;
        buildTree(tree,value);
    }
    InOrder(tree);
    Node*dll=convert(tree);
    printDll(dll);
}
