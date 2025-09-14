#include <iostream>
using namespace std;

struct Node
{
    int data;
    Node *prev, *next;
};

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

    cout << "Enter value for head node: ";
    cin >> data;
    Node* head = new Node;
    head->data = data;
    head->prev = head->next = nullptr;
    Node* temp = head;
    
    for (int i = 2; i <= n; i++) {
        cout << "Enter value: ";
        cin >> data;
        Node* newNode = new Node;
        newNode->data = data;
        newNode->next = nullptr;
        newNode->prev = temp;
        temp->next = newNode;
        temp = newNode;
    }

    cout << "Original List: ";
    print(head);

    int value;
    cout << "Enter value to delete: ";
    cin >> value;
    head = deleting(head, value);
    cout << "After deleting value " << value << ": ";
    print(head);

    return 0;
}

