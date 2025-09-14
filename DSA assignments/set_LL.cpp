#include <iostream>
using namespace std;

struct Node
{
    int data;
    Node*next;
    Node(int x): data(x),next(nullptr){}
};
Node *insertValue(Node* head,int data){ //insertion in order
    Node* node=new Node(data);
    //node->data=data; //please remember to initialize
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

Node* mergeList(Node* s1,Node* s2){
    s1->next=nullptr;
    s2->next=nullptr;

    if(!s1) return s2;
    if(!s2) return s1;

    if(s1->data<=s2->data){
        s1->next=mergeList(s1->next,s2);
        return s1;
    }else{
        s2->next=mergeList(s1,s2->next);
        return s2->next;
    }
}
Node *unionList(Node*s1, Node* s2){
    Node* finalList=new Node(0); //initialize like this when making a new list
    Node*last=finalList;
    while (s1 && s2){
        //for smaller in set1
        if(s1->data<s2->data){
            last->next=new Node(s1->data);
            last=last->next;
            s1=s1->next;
            //last=last->next;
        }else if(s1->data>s2->data){
            last->next=new Node(s2->data);
            last=last->next;
            s2=s2->next;
        }else{
            last->next=new Node(s1->data); //see how we skipped the duplicates
            last=last->next;
            s1=s1->next;
            s2=s2->next;
        }
        
    }
    //for remaining in either set
    while(s1){
        last->next=new Node(s1->data);
        last=last->next;
        s1=s1->next;
    }
    while(s2){
        last->next=new Node(s2->data);
        last=last->next;
        s2=s2->next;
    }
    last->next=nullptr;
    return finalList->next;
}
Node* intersection(Node*s1,Node*s2){
    Node*finalList=new Node(0);
    Node*last=finalList;
    while(s1&&s2){
        
        if (s1->data < s2->data)  {   s1 = s1->next; }
        else if (s2->data < s1->data) {s2 = s2->next;}
        else{
            last->next=new Node(s1->data);
            last=last->next; //move forward in new list
            s1=s1->next; //move forward in set 1
            s2=s2->next; //move forward in set 2
       /* }else{
            s1=s1->next;
            s2=s2->next;
        }
            */
    }
}
    return finalList->next;
}

Node* difference(Node*s1,Node*s2){ 
    Node*finalList=new Node(0);
    Node*last=finalList;
    while(s1 && s2){
        if(s1->data<s2->data){
            last->next=new Node(s1->data);
            last=last->next; //move forward in new list
            s1=s1->next;
        }else if(s2->data<s1->data){
            s2=s2->next;
        }else{ //if same then skipS
            s1=s1->next;
            s2=s2->next;
        }
}while(s1){
    last->next=new Node(s1->data);
    last=last->next; //move forward in new list
    s1=s1->next;

}
return finalList->next;
}

Node* customInsertion(Node*list,int n,int k){
    Node*temp=list;
    while(temp){
        if(temp->data==n){
            Node* newNode=new Node(k);
            newNode->next=temp->next;
            temp->next=newNode;
            }
        temp=temp->next;
    }
    return list;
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
    Node *s1 = nullptr, *s2 = nullptr, *finalList = nullptr;
    int choice;

    do {
        cout << "\n=== SET OPERATIONS MENU ===\n"
             << "1) Input Set 1\n"
             << "2) Input Set 2\n"
             << "3) Show Union\n"
             << "4) Show Intersection\n"
             << "5) Show Difference (Set1, Set2)\n"
             << "6) Custom Insert into a List\n"
             << "7) Merge Set1 and Set2 \n"
             << "0) Exit\n"
             << "Choose an option: ";
        cin >> choice;

        switch (choice) {
        case 1: {
            int n, v;
            cout << "Enter size of Set 1: ";
            cin >> n;
            s1 = nullptr;
            for (int i = 0; i < n; ++i) {
                cout << " Enter value at "<<i<<": ";
                cin >> v;
                s1 = insertValue(s1, v);
            }
            break;
        }
        case 2: {
            int n, v;
            cout << "Enter size of Set 2: ";
            cin >> n;
            s2 = nullptr;
            for (int i = 0; i < n; ++i) {
                cout << " Enter value at "<<i<<": ";
                cin >> v;
                s2 = insertValue(s2, v);
            }
            break;
        }
        case 3:
            if (!s1 || !s2) {
                cout << "Please input both sets first.\n";
            } else {
                finalList = unionList(s1, s2);
                cout << "Union: ";
                printList(finalList);
            }
            break;

        case 4:
            if (!s1 || !s2) {
                cout << "Please input both sets first.\n";
            } else {
                finalList = intersection(s1, s2);
                cout << "Intersection: ";
                printList(finalList);
            }
            break;

        case 5:
            if (!s1 || !s2) {
                cout << "Please input both sets first.\n";
            } else {
                finalList = difference(s1, s2);
                cout << "Difference (Set1 - Set2): ";
                printList(finalList);
            }
            break;

        case 6: {
            Node* list = nullptr;
            int m, n, k;
            cout << "Enter size of the list: ";
            cin >> m;
            for (int i = 0; i < m; ++i) {
                cout << " Enter value at "<<i<<": ";
                cin >> n;
                list = insertValue(list, n);
            }
            cout << "Insert value after which node? ";
            cin >> n;
            cout << "Value to insert: ";
            cin >> k;
            list = customInsertion(list, n, k);
            cout << "After custom insert: ";
            printList(list);
            break;
        }

        case 7:
            if (!s1 || !s2) {
                cout << "Please input both sets first.\n";
            } else {
                finalList = mergeList(s1, s2);
                cout << "Merged List: ";
                printList(finalList);
            }
            break;

        case 0:
            cout << "Goodbye!\n";
            break;

        default:
            cout << "Invalid choice, try again.\n";
        }

    } while (choice != 0);

    return 0;
}




