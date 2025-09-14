#include <iostream>
#include <array>
using namespace std;

int main(){
    int heap[]={1, 4, 5, 2, 3, 6, 7, 8, 9, 10};
    int size=10;
    int k=2;

    for (int i=1; i<size-1;i++){
        int current=heap[i];
        int j=i-1;
        
        while(j>=max(0,i-k) && heap[j]>current){
            heap[j+1]=heap[j];
            j--;
            heap[j+1]=current;
            
        }
        
    }
    for(int val:heap){
        cout<<val<<" ";
    }
    return 0;
}

