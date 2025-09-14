#include <iostream>
#include<algorithm>
using namespace std;

struct tree
{
    int data;
    tree*n1;
    tree*n2;
    tree*n3;
    tree* n4;
};
int height(tree*root){
    if(!root)
    return 0;
       int h1=height(root->n1);
       int h2=height(root->n2);
       int h3=height(root->n3);
       int h4=height(root->n4);
       return 1+max({h1,h2,h3,h4});
    
}

tree* divideTree(int arr[],int size){
    if (size<=0)
    return nullptr;
    if (size == 1) {
        tree* leaf = new tree();
        leaf->data = arr[0];
        leaf->n1 = leaf->n2 = leaf->n3 = leaf->n4 = nullptr;
        return leaf;
    }
    tree*root=new tree();
    root->n1 = root->n2 = root->n3 = root->n4 = nullptr;
    int median=size/2;
    int medianValue=arr[median];
    cout<<"The median value is: "<<medianValue;
    root->data=arr[median];

    
    int *s1=new int [size];
    int s1Count=0;
    int* s2=new int[size];
    int s2Count=0;
    int* s3=new int[size];
    int s3Count=0;
    int* s4=new int[size];
    int s4Count=0;
    for(int i=0;i<size;i++){
        if(arr[i]<=medianValue/2){
            s1[s1Count++]=arr[i];
          }
        else if(arr[i]>medianValue/2 && arr[i]<medianValue){
            s2[s2Count++]=arr[i];
        }else if(arr[i]>medianValue && arr[i]<=(3*medianValue)/2){
            s3[s3Count++]=arr[i];
        }else{
            s4[s4Count++]=arr[i];
        }
    }
        root->n1=divideTree(s1,s1Count);
        root->n2=divideTree(s2,s2Count);
        root->n3=divideTree(s3,s3Count);
        root->n4=divideTree(s4,s4Count);
    
    delete[] s1;
    delete[] s2;
    delete[] s3;
    delete[] s4;
    
    return root;
}
void printTree(tree*root){
    if(!root) return;
    cout<<root->data<<" ";
    printTree(root->n1);
    printTree(root->n2);
    printTree(root->n3);
    printTree(root->n4);
}

int main(){
    int size;
    cout<<"Enter the size of the array: ";
    cin>>size;
    int arr[size];
    for(int i=0; i<size;i++){
        cout<<"Enter element at "<<i<<": ";
        cin>>arr[i];
    }
    tree*root=divideTree(arr,size);
    printTree(root);
    cout<<"Height: "<<height(root)<<endl;
    

}
