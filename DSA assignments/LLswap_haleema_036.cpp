#include <iostream>
using namespace std;

struct Node
{
    int value;
    Node* next; //points to next node

    //constructor
    Node(int value){
        this->value=value;
        next=nullptr;
    }
};

//function to swap two nodes
Node* swap(Node* head, int x, int y){
    Node *prevX=nullptr, *currX=nullptr;
    Node *prevY=nullptr, *currY=nullptr;
    Node*prev=nullptr, *curr=head; //for the first or initial node

    //searching for x and y
    while(curr!=nullptr){
        if(curr->value == x){ //if current's value equals x
            prevX=prev;
            currX=curr;
        }else if (curr->value==y){ //if current value equals y
            prevY=prev;
            currY=curr;
        }
        //let ll proceed (increments)
        prev=curr;
        curr=curr->next;
    }
    //if either of the node is missing return head
    if(currX==nullptr || currY==nullptr)
    return head;

    //updating links for prev 
    if(prevX!=nullptr){
        prevX->next=currY;
    }else{
        head=currY; //if x was the head, y becomes the new head
    }

    if(prevY!=nullptr){
        prevY->next=currX;
    }else{
        head=currX; 
    }

    //Swap
    Node*temp=currY->next;
    currY->next=currX->next;
    currX->next=temp;

    return head;
}
    //print
    void print(Node* head){
        Node* temp=head;
        while (temp!=nullptr)
        {
            cout<<temp->value <<" ";
            temp=temp->next;
        }
        cout<<endl;
    }


int main(){
    Node *head=nullptr;
    int n,x,y;

    cout<<"Enter number of nodes: ";
    cin>>n;

    cout<<"Enter values of linked list: ";
    int value;
    cin>>value;
    head=new Node(value);


    Node* temp=head;
    for (int i=1; i<n; i++){
        cin>>value;
        temp->next=new Node(value);
        temp=temp->next;
    
    }

    cout<<"Enter two values to swap: ";
    cin>>x>>y;

    head=swap(head,x,y);

    cout<<"After swapping: ";
    print(head);

    return 0;
    }


