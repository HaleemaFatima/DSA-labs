#include <iostream>
#include <algorithm>
using  namespace std;

const int MAX_SIZE=25;
float heap[MAX_SIZE];

void insertValue(int size,float value){
    //int value;
    for (int i=0; i<size;i++){
        int parent=(i-1)/2;
    if(i>=0 && heap[i]>heap[parent]){
        swap(heap[parent],heap[i]);
    }
    }
}
void mirrorImage(int size){
    for (int i=0; i<size; i++){
        
    int Lchild=(2*i)+1;
    int Rchild=(2*i)+2;
    if(Lchild<size && Rchild<size)
    swap(heap[Rchild],heap[Lchild]);
}
}
void printHeap(int size){
    for (int i=0; i<size;i++){
        cout<<heap[i]<<" ";
        cout<<endl;
    }
}
bool searchNode(int size,float x){
    for(int i=0;i<size;i++){
        if(x==heap[i])
        return true;
    }
    return false;
}
void findFam(int size,float x){
    if(!searchNode(size,x)) {
        cout<<"Value not found";
    }else{
        float pre,suc;
        sort(heap,heap+size);
        for(int i=0; i<size;i++){
            cout<<heap[i]<<" ";
            if(heap[i]<x){
                pre=heap[i];
            }if(heap[i]>x && heap[i]<suc){
                suc=heap[i];
            }
            
        }
        cout<<"Predecessor of x is: "<<pre<<endl;
        cout<<"Successor of x is: "<<suc<<endl;
    }
}
int main(){
    int size;
    float x;
    cout<<"Enter the size of heap: ";
    cin>>size;
    for(int i=0; i<size;i++){
        cout<<"Enter element at "<<i<<": ";
        cin>>heap[i];
        insertValue(size,heap[i]);
    }
    printHeap(size);

    mirrorImage(size);
    cout<<"After mirroring: "<<endl;
    printHeap(size);

    cout<<"Enter the value you want the pre and sucs of: ";
    cin>>x;
    findFam(size,x);

    cout<<"Total number of nodes in tree is: "<<size;

    return 0;
}
