#include <iostream>
#include <array>
using namespace std;

const int MAX_SIZE=10;
int hashtable[MAX_SIZE];
int insert(){
    int value;
    cout<<"Enter a value you want to insert: ";
    cin>>value;
    int index=value%10;
    if(hashtable[index]==-1){ //check if index is occupied
        hashtable[index];
    }else{
    index++; //increment index and insert
    while(hashtable[index]!=-1){ //if the increment index is occupied as well go for while loop
        index=(index+1)%10;
        //index=(index+i*i)%10; quadratic works with for loop;
    }
    hashtable[index]=value;
}
if(index==MAX_SIZE){
    index=0;
}
    return value;
}
int main(){

    int n;
    cout<<"Enter the size of table please: ";
    cin>>n;
    //creating table
    for(int i=0; i<MAX_SIZE; i++){
        hashtable[i]-1;
    }
    for (int i=0; i<n; i++){
        insert();
    }
    return 0;
}
