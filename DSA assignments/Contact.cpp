#include <iostream>
#include <cctype>
using namespace std;

struct Contact
{
    string name;
    Contact* next;
};

Contact* contactList[26];

int hashFun(string name){
    return toupper(name[0])-'A'; //string is an array too and it captilize the first letter of string [0]
}
void insertName(string name){
    int index=hashFun(name); 
    if(contactList[index]==nullptr){
        contactList[index]=new Contact{name,nullptr};
    }else{
        Contact*temp=contactList[index];
        while(temp->next!=nullptr){
            temp=temp->next;
        }
        temp->next=new Contact{name,nullptr};
    }
}
void display(){
    for (int i=0;i<26;i++){
    cout<<"Contacts under "<<char('A'+i)<<": ";
    Contact*temp=contactList[i];
    if(temp==nullptr){
        cout<<"No contacts"<<endl;
        continue;
    }
    while(temp!=nullptr){
        cout<<temp->name<<"-> ";
        temp=temp->next;
    }
    cout<<"NULL"<<endl;
    }
}
int main(){
    string name;
    int size;
    cout<<"How many contacts you want to add: ";
    cin>>size;
    cin.ignore();
    for (int i=0; i<26;i++){
        contactList[i]=nullptr;
    }
    for (int i=0; i<size;i++){
        cout<<"Enter a name: ";
        getline(cin,name);
        insertName(name);
    }
    display();
    return 0;
}

