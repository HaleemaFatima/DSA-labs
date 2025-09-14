#include <iostream>
#include <array>
using namespace std;

struct Node{
    int data;
    Node* next;
};
Node* top=nullptr;

void push(int value);
int pop();
int main(){

int n;
cout<<"Enter size of stack: ";
cin>>n;

for(int i=0; i<n;i++){
    int value;
    cout<<"Enter value to push "<<i<<": ";
    cin>>value;
    push(value);
}

for (int j=0; j<n;j++){
    cout<<"Popped: "<<pop()<<endl;
    }
return 0;
}
void push(int value){
    Node* newNode=(Node*)malloc(sizeof(Node));
    
        newNode->data=value;
        newNode->next=top; 
        top=newNode;
    }

int pop(){
    if (top==nullptr){
        cout<<"Stack underflow"<<endl;
        return -1;
    }
    int poppedValue=top->data;
    Node*temp=top;
    top=top->next;
    free(temp);
    return poppedValue;
        
    
}
