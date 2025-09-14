#include <iostream>
#include <string>
using namespace std;
#define GLOBALSPACE 5


struct tree
{
    string data;
    tree*left,*right;
    tree(string x):data(x),left(nullptr),right(nullptr){};
};
tree*buildTree();
bool isEqual(tree*t1,tree*t2);
bool sameStructure(tree* t1,tree* t2);
bool isMirror(tree*t1,tree*t2);
void print2D(tree*r, int space);


int main(){
    //string str1, str2;
    cout<<"Enter elements in pre order for Tree 1 (# represents null): ";
    tree* t1=buildTree(); //input is being taken in this method
    //cin>>str1;

    cout<<"Enter elements in pre order for Tree 2 (# represents null): ";
    //cin>>str2;
    
    tree*t2=buildTree();

    cout<<"---Tree 1 ---"<<endl;
    print2D(t1,GLOBALSPACE);
    cout<<"---Tree 2 ---"<<endl;
    print2D(t2,GLOBALSPACE);
    
    cout<<boolalpha<<"is equal? "<<isEqual(t1,t2)<<endl;
    cout<<boolalpha<<"has same structure? "<<sameStructure(t1,t2)<<endl;
    cout<<boolalpha<<"is mirror? "<<isMirror(t1,t2)<<endl;

}
tree*buildTree(){
    string token;
    //cout<<"Enter a string to build the tree (# for null values): "; //will be asked recursive
    cin>>token;
    if(token=="#") return nullptr;
    tree*t=new tree(token);
    t->left=buildTree();
    t->right=buildTree();
    return t;

}



bool isEqual(tree*t1,tree*t2){
    if(!t1&&!t2){
        return true;
    }
    else if(!t1 || !t2){
        return false;
    }else if(t1->data!=t2->data) {
        return false;  
    }else{
        return isEqual(t1->left,t2->left) && isEqual(t1->right,t2->right);
    }
}
bool sameStructure(tree* t1,tree* t2){
    if(!t1&&!t2){
        return true;
    }else if(!t1 || !t2){
        return false;
    //}else if(t1!=t2){ its basically saying oh do the pointers have the same address
        //return false;
    }else{
        return sameStructure(t1->left,t2->left) && sameStructure(t1->right,t2->right);
    }
}
bool isMirror(tree*t1,tree*t2){
    if(!t1&&!t2){
        return true;
    }
    else if(!t1 || !t2){
        return false;
    }else if(t1->data!=t2->data) {
        return false;  
    }else{
        return isEqual(t1->left,t2->right) && isEqual(t1->right,t2->left);
    }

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
    print2D(r->left,space);

}
