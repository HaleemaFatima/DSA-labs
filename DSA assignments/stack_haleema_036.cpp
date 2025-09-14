#include <iostream>
#include <array>
using namespace std;
int n;
int top=0;
const int MAX_SIZE=10;
int stack[MAX_SIZE];

void push(int value);
int pop();
int main(){


cout<<"Enter size of stack: ";
cin>>n;

for(int i=0; i<n;i++){
    int value;
    cout<<"Enter value to push "<<i<<": ";
    cin>>value;
    push(value);
}

for (int j=0; j<n;j++){
    //int value;
    cout<<"Popped: "<<pop()<<endl;
    //cin>>value;
    
}


return 0;
}
void push(int value){
    if (top==MAX_SIZE){
        cout<<"Stack overflow"<<endl;
    }else{
        stack[top++]=value;
    }
}
int pop(){
    if (top==0){
        cout<<"Stack underflow"<<endl;
        return -1;
    }else{
        return stack[--top];
    }
}
