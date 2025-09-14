#include <iostream>
#include <algorithm>
using namespace std;

struct Node
{
    int data;
    Node *prev, *next=nullptr;
};

Node* insertValue(Node* head, int data) {
    Node* node = new Node();
    node->data = data;

    // Case 1: Empty list
    if (!head) {
        return node;
    }

    // Case 2: Insert before current head
    if (data < head->data) {
        node->next = head;
        head->prev = node;
        return node;
    }

    // Case 3: Insert in middle or end
    Node* temp = head;
    while (temp->next && temp->next->data < data) {
        temp = temp->next;
    }

    node->next = temp->next;   // may be nullptr if at end
    node->prev = temp;
    if (temp->next) {
        temp->next->prev = node; //make the very next element's -> prev point to node
    }
    temp->next = node; //make the temp ->next point to node

    return head;
}

Node* reverseList(Node*head){
    if(!head) return head;
    Node*last=nullptr;
    Node*temp=head;
    
    while(temp){
        swap(temp->prev,temp->next);
        last=temp; //make last the current head
        temp=temp->prev; //move backwards
    }
    return last;
}
Node *copyList(Node*head){
    if(!head) return head;
    
    Node *dupList=new Node();
    dupList->data=head->data; //copy the data
    dupList->prev=nullptr;
    //newPrev=copyList(head->prev); infinite recursion
    dupList->next=copyList(head->next);
    if(dupList->next){
        dupList->next->prev=dupList;
    }
    return dupList;
}


void print(Node* head) {
    Node* curr = head;
    while (curr != nullptr) {
        cout << curr->data << " ";
        curr = curr->next;
    }
    cout << endl;
}

int main(){
    
    int n, data;
    cout << "Enter the number of nodes: ";
    cin >> n;
    Node*head=nullptr;

    
    for (int i = 0; i < n; i++) {
        cout << "Enter value at "<<i<<": ";
        cin >> data;
        head=insertValue(head,data);

    }

    cout << "Original List: ";
    print(head);
    Node*newList=copyList(head);
    cout<<"After reversing: ";
    newList=reverseList(newList);
    print(newList);

}