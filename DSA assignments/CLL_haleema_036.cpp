#include <iostream>
using namespace std;

struct Node {
    int data;
    Node *next;
};

//delete function
Node* deleting(Node* head, int value) {
    if (head == nullptr)
        return nullptr;
    
    Node* curr = head;
    Node* prev = nullptr;
    
    
    if (head->data == value) {
        Node* temp = head;
        while (temp->next != head) //finding last node
            temp = temp->next;
        temp->next = head->next;
        head = head->next;
        free(curr);
        return head;
    }
    //searching
    curr = head->next;
    prev = head;
    while (curr != head) {
        if (curr->data == value) {
            prev->next = curr->next;
            free(curr);
            return head;
        }
        prev = curr;
        curr = curr->next;
    }
    return head;
}
//print
void print(Node* head) {
    if (head == nullptr)
        return;
    
    Node* temp = head;
    while (temp != nullptr) {
        cout << temp->data << " ";
        temp = temp->next;
        if (temp == head)
            break;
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
    head->next = head;
    Node* temp = head;
    
    for (int i = 2; i <= n; i++) {
        cout << "Enter value for node " << i << ": ";
        cin >> data;
        Node* newNode = new Node;
        newNode->data = data;
        newNode->next = head;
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
