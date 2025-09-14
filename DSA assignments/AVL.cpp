#include <iostream>
using namespace std;

#define _SPACE 5

struct avl
{
    int value;
    avl *left;
    avl *right;
};
//function prototypes
avl* insert(avl *r, avl *node);
avl*deleteNode(avl*r,int v);
void searchNode(avl*r,int v)
void printAvl(avl *r, int space);
int height(avl *r);
avl*minValueNode(avl*node);
int getBalanceFactor(avl *n);
avl* rightRotate(avl *y);
avl* leftRotate(avl *x);

int main(){
    cout<<"AVL INSERT"<<endl;
    avl *root=NULL;
    int size;
    int value;
    int v;

    cout<<"Enter number of elements: ";
    cin>>size;

    cout<<"Enter values to insert: ";
    for(int i=0; i<size; i++){
        cin>>value;
    
        
    avl *node=new avl(); //new node for each value
    node->value=value;
    node->left=node->right=nullptr;

    root=insert(root,node); //insert 
    }
    
    printAvl(root,0);

    cout<<"DELETE"<<endl;
    cout<<"Enter value to delete: ";
    cin>>v;
    searchNode(root,v);
    root=deleteNode(root,v);

    printAvl(root,0);

    
    
}

//function to insert a value in avl tree
avl* insert(avl *r, avl *node){
    if(r==NULL){
        //r=node; //new value is the root node
        //avl*r=new avl(); //root value
        cout<<"Value inserted successfully!"<<endl;
        return node;
    }
    if(node->value<r->value){ //if the new node value is less than root, then insert at left
        r->left=insert(r->left,node);
    }else if(node->value>r->value){ //if its greater than root, then insert at right
        r->right=insert(r->right,node);
    }else{
        cout<<"No duplicate values";
        return r;
    }
    int bf=getBalanceFactor(r); //getting balance factor

    if(bf>1 && node->value<r->left->value){ //LL rotation
        return rightRotate(r);
    }
    if(bf<-1 && node->value <r->right->value){ //RR rotation
        return leftRotate(r);
    }
    if(bf>1 && node->value>r->left->value){ //LR rotation
        r->left=leftRotate(r);
        return rightRotate(r);
    }
    if(bf<-1 && node->value<r->right->value){ //RL rotation
        r->right=rightRotate(r);
        return leftRotate(r);
    }
    return r;
    }
    avl *deleteNode(avl*r, int v){
        if(r==NULL){
            return r;
        }else if(v<r->value){ //if value is smaller than root
            r->left=deleteNode(r->left,v);
        }else if(v>r->value){ //if value is greater than root
            r->right=deleteNode(r->right,v);
        }else{
            if(r->left==nullptr){ //node with only right child
                avl*temp=r->right;
                delete r;
                return temp;
            }else if(r->right==nullptr){ //node with only left child
                avl*temp=r->left;
                delete r;
                return temp;
            }else{
                avl*temp=minValueNode(r->right);
                r->value=temp->value;
                r->right=deleteNode(r->right,temp->value);
            }
        }
        int bf=getBalanceFactor(r);
        if(bf==2 && getBalanceFactor(r->left)>=0){
            return rightRotate(r);
        }else if(bf==2 && getBalanceFactor(r->left)==-1){
            r->left=leftRotate(r->left);
            return rightRotate(r);
        }else if(bf==-2 && getBalanceFactor(r->right)<=0){
            return leftRotate(r);
        }else if(bf==-2 && getBalanceFactor(r->right)==1){
            r->right=rightRotate(r->right);
            return leftRotate(r);
        }
        return r;
    }

void searchNode(avl*r,int v){
    if(r==NULL){
        cout<<"Not found"<<endl;
        return;
    }
    if(r->value==v){
        cout<<"Value found"<<endl;
    }else if(v<r->value){
        searchNode(r->left,v);
    }else{
        searchNode(r->right,v);
    }
}

    //printing tree
void printAvl(avl*r, int space){
        if(r==NULL){
            return;
        }
        space+=_SPACE; //increase distance between levels
        printAvl(r->right,space); //process right child first
        cout<<endl;

        for(int i=_SPACE; i<space; i++)  cout<<" ";
            cout<<r->value<<endl;

            printAvl(r->left,space); //process left child 7
        }
    //calculating height
int height(avl*r){
    if(r==nullptr){
        return -1;
    }else{
        int lheight=height(r->left);
        int rheight=height(r->right);

        if(lheight>rheight){
            return(lheight+1);
        }else{
            return(rheight+1);
        }
    }
}
avl* minValueNode(avl*node){
    avl*current=node;
    //loop down to find the leftmost leaf
    while(current->left!=NULL){
        current=current->left;
    }
    return current;
}
//getting balance factor
int getBalanceFactor(avl*n){
    if(n==NULL){
        return -1;
    }else{
        return height(n->left)-height(n->right);
    }
}
//right rotate method
avl *rightRotate(avl*y){
    avl*x=y->left;
    avl*t2=x->right;

    //perform rotation
    x->right=y;
    y->left=t2;
    return x;
}
//left rotate method
avl*leftRotate(avl*x){
    avl*y=x->right;
    avl*t2=y->left;

    //perform rotation
    y->left=x;
    x->right=t2;
    return y;
}