#include <iostream>
#include <array>
using namespace std;

struct Node
{
    int data;
    Node*next;
    //bool filled =false;
};
//const int MAX_SIZE=10;
Node* hashtable [10];

int insert(){
    int value;
    cout<<"Enter a value you want to insert: ";
    cin>>value;
    int index=value%10;
    if(hashtable[index]==nullptr){
        //cout<<"Before insert: "<<hashtable[index]<<endl; //visualizing
        hashtable[index]=new Node{value,nullptr}; //putting data=value,next=null
        //cout<<"After insert: "<<hashtable[index]<<endl;
    }else{
        //creating linked list
        Node*temp=hashtable[index]; //this is head
        while(temp->next!=nullptr){ //where we got stuck if its not empty what to do
            temp=temp->next;
        }
        temp->next=new Node{value,nullptr};
    }
    return value;
}
void display(){
    for (int i=0;i<10;i++){
        cout<<"Index "<<i<<": ";
        Node*temp=hashtable[i];
        while(temp!=nullptr){
            cout<<temp->data<<"-> ";
            temp=temp->next;
        }
    }
}
int main(){
    //creating table
    for(int i=0;i<10;i++){
        hashtable[i]=nullptr;
    }
    for (int i=0;i<10;i++){
        insert();
    }
    display();
    return 0;
    
}

