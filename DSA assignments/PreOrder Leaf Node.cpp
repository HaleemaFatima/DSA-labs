#include <iostream>
using namespace std;

 struct BST
 {
    int value;
    BST* left;
    BST* right;
 };
  
 void findLeaf(BST* r){
    //if(r==nullptr)
        
    int v=r->value;
    if(r->left!=nullptr && r->left->value<v){
        findLeaf(r->left); //traverse to left
    }
    if(r->right!=nullptr && r->right->value>v){
        findLeaf(r->right); //traverse to right
    }else{ 
        if(r->left==nullptr && r->right==nullptr){
            cout<<r->value<<" ";
        }
    }
    
 } 
    /*
   void findLeaf(BST*r){
    if(!r) return; //null
    if(!r->left && !r->right){ //no child means leaf
        cout<<r->value<<" ";
        return;
    }
    findLeaf(r->left); //otherwise traverse
    findLeaf(r->right); 

   }
   */
 BST* insert(BST*r,int v){
    if(r==NULL){ 
        cout<<"Value inserted successfully" <<endl;
        BST*temp=new BST(); //works as node
        temp->value=v;
        temp->left=nullptr;
        temp->right=nullptr;
        return temp;
    }
    if(v<r->value){
        r->left=insert(r->left,v);
    }else{
        r->right=insert(r->right,v);
    }
    return r;
 }
 void printBST(BST*r){
    if(r==NULL){
        return;
    }
    cout<<r->value<<" ";
    printBST(r->left);
    printBST(r->right);

 }

 int main(){
    BST*root=nullptr;
    int size;
    int v;
    cout<<"Enter size of the tree: ";
    cin>>size;
    
    for(int i=0; i<size;i++){
    cout<<"Enter value at "<<i<<": ";
        cin>>v;
        root=insert(root,v);
    }
    printBST(root);
    cout<<"\n";
    cout<<"Leaf Nodes: "<<endl;
    findLeaf(root);
    cout<<"\n";

 }