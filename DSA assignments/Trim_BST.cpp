#include <iostream>
using namespace std;

#define GLOBALSPACE 5

struct BST
{
    int value;
    BST*left;
    BST*right;
};
BST*trim(BST*r, int low, int high){
    if(!r) return r;
    if(r->value<low){
        return trim(r->right,low,high); //if value is smaller than low, replace it with the greater value that lies on its right
    }
    if(r->value>high){
        return trim(r->left,low,high); //if value is greater than high, replace it with lower value that lies on its left
    }else{
    r->left=trim(r->left,low,high);
    r->right=trim(r->right,low,high);
    }
    return r;
    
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
 void print2D(BST*r,int space){
    if(r==nullptr) return;
    
    space+=GLOBALSPACE;
    print2D(r->right,space);
    for(int i=GLOBALSPACE;i<space;i++){
        cout<<" ";
    }
    cout<<r->value<<endl;
    print2D(r->left,space);
}

int main(){
    BST*root=nullptr;
    int v,size,high,low;
    cout<<"Enter the size of tree: ";
    cin>>size;

    for(int i=0; i<size;i++){
        cout<<"Enter element at "<<i<<": ";
        cin>>v;
        root=insert(root,v);
    }
    print2D(root,GLOBALSPACE);
    cout<<"Enter the lowest value you want to keep: ";
    cin>>low;

    cout<<"Enter the highest value you want to keep: ";
    cin>>high;
    root=trim(root,low,high);
    print2D(root,GLOBALSPACE);

}
