#include <iostream>
#include <array>
using namespace std;

const int MAX_SIZE=25;
int heap[MAX_SIZE];

void insertValue(int size,int value){
    //int value;
    for (int i=0; i<size;i++){
        int parent=(i-1)/2;
    if(i>0 && heap[i]>heap[parent]){
        int temp=heap[i];
        heap[i]=heap[parent];
        heap[parent]=temp;
    }
    }
}
void downHeapify(int size){
for (int i=0; i<size;i++){
    int parent=i;
    int Lchild=(2*i)+1;
    int Rchild=(2*i)+2;
    
    if(Lchild < size-1 && heap[parent]<heap[Lchild]){
        int temp=heap[parent];
        heap[parent]=heap[Lchild];
        heap[Lchild]=temp;
    }else if(Rchild < size-1 && heap[parent]<heap[Rchild]){
        int temp=heap[parent];
        heap[parent]=heap[Rchild];
        heap[Rchild]=temp;
    }
}
}
void deleteValue(int& size){
    
    swap(heap[0],heap[size-1]);
    /*int temp=heap[size-1];
    heap[size-1]=heap[0];
    heap[0]=temp;
*/
    size--; //deleting the last element
    downHeapify(size); //sending the array after the deletion of last element

    //deleteValue(size);


    
    
    //return deleteValue(size-1);
    }
    void printHeap(int size){
        for (int i=0; i<size;i++){
            cout<<heap[i]<<" ";
        }
        cout<<endl;
    }

int main(){
    int n;
    //int value;
    cout<<"Enter size of array: ";
    cin>>n ;
    for (int i =0; i<n;i++){
    cout<<"Enter value at "<<i<<": ";
        cin>>heap[i];
        insertValue(i+1,heap[i]);
    }
    
    printHeap(n);
    //int finalSize=deleteValue(n);
    deleteValue(n);
    cout<<"After deleting: "<<endl;
    printHeap(n);

    return 0;
    

}

