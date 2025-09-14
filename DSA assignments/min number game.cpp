#include <iostream>
#include <array>
#include <algorithm>
using namespace std;

const int MAX_SIZE=10;
int n;
int topArr=0; //for pushing into arr
//int topNum=0;
int arr[MAX_SIZE];
int nums[MAX_SIZE];

void push(int value);
int pop();

int main(){
    int current;
    cout<<"Enter the size of array: ";
    cin>>n;

    //input
    for(int i=0; i<n;i++){
        cout<<"Enter number at "<<i<<": ";
        cin>>nums[i];
    }
    //sort in ascending order
    sort(nums,nums+n);

    //game logic
    
    int index=0;
    while(index<n){
        int alice=nums[index]; //Alice pops min
        int bob=nums[index+1]; //bob pops min

        push(bob); //bob appends first
        push(alice); //then alice

        index+=2; //increment to two times

    }
    cout<<"Final array: ";
    for(int i=0; i<n;i++){
         cout<<arr[i]<<" ";

    }
    cout<<endl;
    return 0;
}

void push(int value){
    arr[topArr++]=value;
}

