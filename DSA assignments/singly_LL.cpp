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
        /* Node*temp=new Node();
        if(temp->next==nullptr){
            temp->next=node;
            node->next=nullptr;
        }
        Node*temp=head; //why initializing again and again when already got one object
           while(temp->next!=nullptr){ //traversing loop
                temp=temp->next; //equivalent to i++
           }
           temp->next=node;
           node->next=nullptr;
           */
    
    return head; //returning list
}
Node* insertAtEnd(Node* head, int val) {
    Node* newNode = new Node();
    newNode->data=val;
    if (head == nullptr) {
        head = newNode;           // Empty list: new node becomes head
        return head;
    }
    Node* temp = head;
    while (temp->next != nullptr) { 
        temp = temp->next;        // Traverse to the last node
    }
    temp->next = newNode;         // Link new node at the end
    return head;
}
Node *removeDuplicates(Node *head) {
    Node *t1, *t2;
    //*j = 0;
    t1 = head;
    if (t1 != NULL) t2 = t1->next;
    else return head;
    //*j = 1;
    if (t2 == NULL)
        return head;
    while (t2 != NULL) {
        if (t1->data != t2->data) { //when they are distinct
           // (*j)++; 
            t1->next = t2; //this line of code apne rishte naate duplicate wale ke sath tor ker aage chala jata he, as this if gets executed when the elements are distinct
            t1 = t2; // S2
        }
        t2 = t2->next;
    }
    t1->next = NULL;
    return head;
}

Node* reverseList(Node*head){
    Node*prev=nullptr;
    Node*curr=head;
    Node*next;
    //Node*next=curr->next;  it will only capture one value out of the loop but we wanna move forward
    if(!head) return head;
    while(curr){
        next=curr->next;
        //next=prev;  overwrites the value and it never works 
        curr->next=prev;
        //moving pointer one position aage
        prev=curr;
        curr=next;
    }
    //return head would return the first node
    return prev;
}
bool isPalindrome(Node*list1,Node*list2){
    if(!list1 && !list2) return true;
    while(list1 && list2){
        if(list1->data!=list2->data)
        return false;

        list1=list1->next;
        list2=list2->next;
    }
    return true;
}
Node* copyList(Node*head){
    if(!head) return nullptr; //base case in recursion is so important
    Node* newList=new Node();
    newList->data=head->data;
    newList->next=copyList(head->next); //traversing

    return newList;
}
Node* deleteByKey(Node* head, int key) {
    if (!head) return head;
    // If head needs to be removed
    if (head->data == key) {
        Node* toDelete = head;
        head = head->next;
        delete toDelete;
        return head;
    }
    // Search for the node to delete
    Node* prev = head;
    Node* curr = head->next;
    while (curr) {
        if (curr->data == key) {
            prev->next = curr->next;
            delete curr;
            break;
        }
        prev = curr;
        curr = curr->next;
    }
    return head;
}

void printList(Node*head){
    //Node*temp=head; no need of temp
    while(head){
        //head=head->next; move it after print statement as incremention is done afterwards
        cout<<head->data<<" ";
        head=head->next;
        }
        cout<<endl;
}
int main(){
    Node*list=nullptr;
    int size,value;
    char choice;
    cout<<"Enter the size of the list: ";
    cin>>size;
    for(int i=0;i<size;i++){
        cout<<"Enter elements at "<<i<<": ";
        cin>>value;
        list=insertAtEnd(list,value);
    }
    printList(list);

    Node* dupList=copyList(list);

    cout<<"Do you want to reverse the list (y/n): ";
    cin>>choice;

    if(choice=='y'){
        //list=reverseList(dupList); this line causing issue as we only need to reverse the dup so dont assign it in org
        dupList=reverseList(dupList);
        printList(dupList);
    }else if(choice == 'n'){
        cout<<"Ok as you wish";
    }else{
        cout<<"Invalid choice";
    }
    cout<<"Check if the list is palindrome: "<<isPalindrome(list,dupList)<<endl;

    
    cout<<"List after removing duplicates: ";

    list=removeDuplicates(list);
    printList(list);
}
