#include <iostream>
using namespace std;

struct BSTNODE {
    int data;
    BSTNODE *lchild;
    BSTNODE *rchild;
};
#define GLOBALSPACE 5

// Function to insert a value into the BST
BSTNODE* insert(BSTNODE* node, int value) {
    if (node == NULL) { 
        BSTNODE* temp = new BSTNODE();
        temp->data = value;
        temp->lchild = NULL;
        temp->rchild = NULL;
        return temp;
    }
     if (value < node->data) { // Insert left
        node->lchild = insert(node->lchild, value);
    } else { // Insert right
        node->rchild = insert(node->rchild, value);
    }
    
    return node; //links create karne he
}

// Function to search for a value in BST
void searchNode(BSTNODE* node, int value) { //we can make it bool too if we want
    if (node == NULL) {  //basecase
        cout << "Not found" << endl;
        return;
    }

    if (node->data == value) {
        cout << "Value found" << endl;
        return;
    } else if (value < node->data) { 
        searchNode(node->lchild, value);
    } else { 
        searchNode(node->rchild, value);
    }
}
BSTNODE* minValueNode(BSTNODE*node){
    BSTNODE*current=node;
    //loop down to find the leftmost leaf
    while(current->lchild!=NULL){
        current=current->lchild;
    }
    return current;
}
BSTNODE* deleteNode(BSTNODE*r, int v){
    //nothing found
    if(r==nullptr){
        cout<<"Not found"<<endl;
    }else if(v<r->data){ //if value smaller go left subtree
        r->lchild=deleteNode(r->lchild,v);
    }else if(v>r->data){ //if value larger go right subtree
        r->rchild=deleteNode(r->rchild,v); 
    }else{ //value found now delete
        if(r->lchild==NULL){ //node with no child or only right child
            BSTNODE*temp=r->rchild;
            delete r;
            return temp;
        }else if(r->rchild==nullptr){//node with only left child
         BSTNODE* temp=r->lchild;
         delete r;
         return temp;
        }else{ //node with two children
            BSTNODE*temp=minValueNode(r->rchild);
            r->data=temp->data;
            r->rchild=deleteNode(r->rchild,temp->data);
        }
    }
    return r;
}
void print2D(BSTNODE*r, int space){
    if(r==NULL){
        return;
    }
    space+=GLOBALSPACE;
    print2D(r->rchild,space);
    cout<<endl;
    for(int i=GLOBALSPACE;i<space;i++){
        cout<<" ";
    }
    cout<<r->data<<"\n";
    print2D(r->lchild,space);

}
//delete code
    /*if(node->data==value){
        if(node->lchild && node->rchild==NULL){
            delete(node);
            return NULL;
        }
        if(node->lchild==NULL){
            BSTNODE*temp=node->lchild;
            delete(node);
            return node->rchild;
        }
        if(node->rchild==NULL){
            BSTNODE*temp=node->rchild;
            delete(node);
            return node->lchild;
        }if(node->lchild && node->rchild!=NULL){

        }

    }
    else if(value<node->data){
       node->lchild= deleteNode(node->lchild,value);
    }else{
        node->rchild=deleteNode(node->rchild,value);
    }*/



// Preorder Traversal (NLR)
void PreOrder(BSTNODE* node) {
    if (node != NULL) {
        cout << node->data << " "; 
        PreOrder(node->lchild);    
        PreOrder(node->rchild);    
    }
}
//InOrder traversal
    void InOrder(BSTNODE* node){
        if(node!=NULL){
            InOrder(node->lchild);
            cout<<node->data<<" ";
            InOrder(node->rchild);
        }
    }

//PostOrder traversal
void PostOrder(BSTNODE* node) {
    if (node != NULL) {
        PreOrder(node->lchild);    
        PreOrder(node->rchild);
        cout << node->data << " ";     
    }
}

int main() {
    BSTNODE *root = NULL; 
    int option,value, size, search,del;

    cout << "Enter the number of elements: ";
            cin >> size;

            cout << "Enter values you want to insert: ";
            for (int i = 0; i <size; i++) {
                cin >> value;
                root = insert(root, value);
            }
        

    do
    {
        cout<<"Choose among the options: "<<endl;
        cout<<"1. Search a node \n";
        cout<<"2. PreOrder Traverse a node\n";
        cout<<"3. InOrder Traverse a node\n";
        cout<<"4. PostOrder Traverse a node\n";
        cout<<"5. Delete a node \n";
        cout<<"6. Print the tree \n";
        cout<<"7. Exit\n";
        cout<<"Enter your choice: ";
        cin>>option;
        switch (option)
        {
        case 1: { //search a node
            cout << "Enter a value to search: ";
            cin >> search;
            searchNode(root, search);
            break;
        }
        case 2: { //preOrder
            cout << "PreOrder Traversal: ";
            PreOrder(root);
            cout << endl;
            break;
        }
        case 3: { //inOrder
            cout << "InOrder Traversal: ";
            InOrder(root);
            cout << endl;
            break;
        }
        case 4: { //postOrder
            cout << "PostOrder Traversal: ";
            PostOrder(root);
            cout << endl;
            break;
        }
        case 5:{ //Delete a node
            cout<<"Enter a value to delete: ";
            cin>>del;
            root=deleteNode(root,del);
            print2D(root,GLOBALSPACE);
            break;

        }
        case 6:{
            print2D(root,GLOBALSPACE);
            break;

        }
        case 7:{
            cout<<"Exiting code...";
            break;
        }
        default:
            cout<<"Invalid choice. Please choose among the options";

            break;
        }
        }while(option!=5);
        return 0;
}
