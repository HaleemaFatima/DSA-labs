#include <iostream>
#include<algorithm>
using namespace std;

struct BST 
{
    int value;
    BST*right;
    BST* left;
};

void inOrder(BST* r){
    if(!r)
    return;
        if(r->left!=nullptr && r->left->value>r->value){ //sort in ascending order
            swap(r->value,r->left->value);
        }
        inOrder(r->left);
        cout<<r->value<<" ";
        inOrder(r->right);
    
}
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
int main(){
    BST*r=nullptr;
    int size;
    int v;
    cout<<"Enter size of the tree: ";
    cin>>size;

    for(int i=0; i<size;i++){
        cout<<"Enter node at "<<i<<": ";
        cin>>v;
        r=insert(r,v);
    }
    inOrder(r);
}
