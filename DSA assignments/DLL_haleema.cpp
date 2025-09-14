#include <iostream>
using namespace std;

struct Node
{
    int data;
    Node *prev, *next;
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
        temp->next->prev = node;
    }
    temp->next = node;

    return head;
}
Node* insertAtEnd(Node* head, int data) {
    Node* newNode = new Node{data, nullptr, nullptr};
    if (!head) {
        // empty list → new node becomes head
        return newNode;
    }
    // traverse to the last node
    Node* tail = head;
    while (tail->next) {
        tail = tail->next;
    }
    // link newNode after tail
    tail->next = newNode;
    newNode->prev = tail;
    return head;
}

Node *findMin(Node*head){
    if(!head || !head->next) return head;
    Node*minPtr=head;
    Node*curr=head->next;
    while(curr){
        if(minPtr->data>curr->data){
            minPtr=curr;
            
        }
        curr=curr->next;
    }
    if(minPtr->prev)
    minPtr->prev->next=minPtr->next;

    if(minPtr->next)
    minPtr->next->prev=minPtr->prev;

    //insertion at head
    minPtr->prev=nullptr;
    minPtr->next=head;
    head->prev=minPtr;

    head=minPtr;
    return minPtr;
}
Node *findMax(Node*head){
    if(!head || !head->next) return head;
    Node*maxPtr=head;
    Node*curr=head->next;
    while(curr){
        if(maxPtr->data<curr->data){
            maxPtr=curr;
        }
        curr=curr->next;
    }

    Node*last=head;
        while(last->next) last=last->next; //finding last to add
    
    if(!maxPtr) return head;
    
    if(maxPtr->prev)
    maxPtr->prev->next=maxPtr->next;

    if(maxPtr->next)
    maxPtr->next->prev=maxPtr->prev;

    last->next=maxPtr;
    maxPtr->prev=last;
    maxPtr->next=nullptr;
    

    return head;


}
int getLength(Node *head){
    Node*list=head;
    int length=0;
    while(list){
        length++;
        list=list->next;
}
    return length;
}
Node* getLast(Node* head) {
    while (head && head->next)
        head = head->next;
    return head;
}
void quickSort(Node*low, Node*high){
    if(high && low!=high && low!=high->next){
        int pivot=high->data;
    
    Node*i =low->prev; //as null set as pivot
    for(Node*j=low; j!=high;j=j->next){
        if(j->data<pivot){
            i=(i==nullptr)?low:i->next; //if i value is null, set the value as low's value else move i forward
            swap(i->data,j->data);
            }
        }
        i=(i==nullptr)?low:i->next;
        swap(i->data,high->data);
        Node*pivotNode=i; //pivot changing
        quickSort(low,pivotNode->prev); //left
        quickSort(pivotNode->next,high); //right recursion
     }
}


int findMiddle(Node*list){
    int length=getLength(list);
    int midIndex=length/2;
    while(midIndex--){
        list=list->next;
    }
    return list->data;
}



//function to delete node
Node * deleting(Node* head, int value){
    if(head==nullptr)
    return nullptr;

    Node* curr=head;
    while(curr !=nullptr && curr->data!= value){ //if the value doesnot equal the specific value (searching)
        curr=curr->next; //proceed to the next value
    }
    if(curr==nullptr)
    return head; //value not found

    if(curr->prev!=nullptr) //for next connection
    curr->prev->next=curr->next; // 1 (cp) -> <- 2 (c)-> <-3 (c) .... 1 -> 3     :)

    if(curr->next!=nullptr) //for prev connection 
    curr->next->prev=curr->prev; // 1(cp) -> <- 2 (c) -> <-3 (cn) .... 1 <- 3 

    if(head == curr) //for head
    head=curr->next; //make the next one head

    free(curr);
    return head;
}
void print(Node* head) {
    Node* curr = head;
    while (curr != nullptr) {
        cout << curr->data << " ";
        curr = curr->next;
    }
    cout << endl;
}
int main() {
    int n, data;
    cout << "Enter the number of nodes: ";
    cin >> n;
    Node*head=nullptr;

    
    for (int i = 0; i < n; i++) {
        cout << "Enter value at "<<i<<": ";
        cin >> data;
        head=insertAtEnd(head,data);

    }

    cout << "Original List: ";
    print(head);

  /*  int value;
    cout << "Enter value to delete: ";
    cin >> value;
    head = deleting(head, value);
    cout << "After deleting value " << value << ": ";
    print(head);
*/  
    cout<<"List with min element as head: ";
    head=findMin(head);
    print(head);

    cout<<"The mid element of list is: "<<findMiddle(head)<<endl;

    cout<<"List with max element is: ";
    head=findMax(head);
    print(head);

    return 0;
}

