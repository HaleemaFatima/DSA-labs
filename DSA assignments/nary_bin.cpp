#include <iostream>
using namespace std;
#define GLOBALSPACE 5

struct tree
{
    int data;
    tree*lchild;
    tree*right;
    tree(int x): data(x),lchild(nullptr),right(nullptr){}
};
tree* insertChild(tree* parent, int val) {
    if (!parent) return nullptr;
    tree* node = new tree(val);
    if (!parent->lchild) { //if there is no child insert at left
        parent->lchild = node;
    } else { //otherwise insert as right sibling (n ary works with left child and right sibling theory)
        tree* cur = parent->lchild;
        while (cur->right)
            cur = cur->right;
        cur->right = node;
    }
    return parent;
}

tree* convert(tree*nt){
    if(!nt) {
       /* bin=nt; //leakage of memory bad thing
        return bin;
        */
       return nt;
    }
    tree*bin=new tree(nt->data);
    if (nt->lchild) //we can omit if conditions as base case handles the nullptr                                
    bin->lchild = convert(nt->lchild);

    if (nt->right)                                       
    bin->right = convert(nt->right);
    

    return bin;
}
void print2D(tree*r, int space){
    if(r==NULL){
        return;
    }
    space+=GLOBALSPACE;
    print2D(r->right,space);
    cout<<endl;
    for(int i=GLOBALSPACE;i<space;i++){
        cout<<" ";
    }
    cout<<r->data<<"\n";
    print2D(r->lchild,space);

}

int main(){
    int size;
    cout<<"Enter the size of the tree: ";
    cin>>size;
    int value;
    cout<<"Enter root value: ";
    cin>>value;
    tree* nt=new tree(value);

    for(int i=1; i<size;i++){
        cout<<"Enter element/node at "<<i<<" : ";
        cin>>value;
        insertChild(nt,value);
    }
    tree*bin=convert(nt);
    print2D(bin,GLOBALSPACE);



}

