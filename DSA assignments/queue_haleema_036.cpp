#include <iostream>
using namespace std;

 struct Queue
{
int data;
Queue*next;
};

//Queue* list=NULL;
Queue*front=NULL;
Queue*rear=NULL;

void enQueue(){
    int value;
    Queue* ptr=new Queue();
    //Queue* temp=value;
    cout<<"Enter a value: ";
    cin>>value;
    if(front == NULL){
        front=rear;
    }
    rear=ptr->next;
}
void deQueue(){
    if(front==NULL){
        cout<<"List is empty";
        return;
    }
    Queue*temp=front;
    front=front->next;
    delete(temp);
}

int main(){
    int size;
    cout<<"Enter the size of queue: ";
    cin>>size;

    for(int i=0; i<size; i++){
        enQueue();
    }

    deQueue();
    return 0;
}
    
