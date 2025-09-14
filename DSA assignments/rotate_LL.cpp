#include <iostream>
using namespace std;

struct Node
{
    int data;
    Node*next=nullptr;
};

Node *insertValue(Node* head,int data){ //insertion in order
    Node* node=new Node();
    node->data=data; //please remember to initialize
    node->next=nullptr;
    if(!head || node->data<head->data){ //insert at beginning
        node->next=head;
        head=node;
        return node;
    }
    Node*temp=head; //insert in middle or end
    while(temp->next && node->data>temp->next->data){ //traversing
        temp=temp->next; //equivalent to i++
    }
        node->next=temp->next; //as for the last element if temp.next was nullptr it will be assigned to node.next, no need to do further coding
        temp->next=node;
    
    return head; //returning list
}

Node* rotateList(Node*head,int k){
    if(!head || k==0) return head;
    Node*last=head;
    while(last->next){
        last=last->next;
    }
    last->next=head; //make it circular, pehle connection banaya
    while(k--){ //doing the rotation, moving elements
        last=head; //phir last ki jagah leli
        head=head->next;

    }
    last->next=nullptr; //whatever the last element is keep its next element null
    return head;
}

void printList(Node*head){
    //Node*temp=head; no need of temp
    while(head){
        //head=head->next; move it after print statement as incremention is done afterwards
        cout<<head->data<<" ";
        head=head->next;
        }
}

int main(){
    Node*list=nullptr;
    int size,value,k;
    char choice;
    cout<<"Enter the size of the list: ";
    cin>>size;
    for(int i=0;i<size;i++){
        cout<<"Enter elements at "<<i<<": ";
        cin>>value;
        list=insertValue(list,value);
    }
    printList(list);

    cout<<"How many times you want to perform rotation: ";
    cin>>k;
    list=rotateList(list,k);
    printList(list);
}