#include <iostream>
using namespace std;

struct Album{
    string name;
    Album *next;
};

void addAlbum(Album*& head,string albumName){
    Album*newAlbum=new Album(); //creating a new album often work as object creation
    newAlbum->name=albumName; //passing album name value to new album
    newAlbum->next=NULL; //works as n, rn pointing same as head

if(head==NULL){ //head and temp pointing towards same album 
    head=newAlbum;
}else{
    Album*temp=head;
    while(temp->next!=nullptr){ //there are values to traverse in list
        temp=temp->next; //moving the temp
 }
 temp->next=newAlbum; //link new album at the end
}
}
//search method
bool search(Album*head, string albumName){
    Album*temp=head;
    while(temp!=nullptr){
        if(temp->name==albumName){
            return true;
        }
        temp=temp->next; //traverse
}
return false;
}

//insert function
void insert(Album*head,string afterAlbum, string newAlbumName){
    if(!search(head,afterAlbum)){
        cout<<"🚨Album "<<afterAlbum<<" not found";
    }
    //traversing the album
    Album*temp=head; //pointing the first album
    while(temp->name!=afterAlbum){ //jab tak album mil nahi jata jiske bad insert karna he
        temp=temp->next; //tab tak isko aage chalate raho
    }
    //temp is pointing to fearless
    Album*newAlbum=new Album(); //creating a new node
    newAlbum->name=newAlbumName; //assigning the value
    
    newAlbum->next=temp->next; //initially temp's next is pointing to speak now
    temp->next=newAlbum; //now temp's next is pointing to fearless tv 

    cout<<"✅Inserted \""<<newAlbumName<<"\"after \""<< afterAlbum<<"\".\n";

}
void deleteAlbum(Album*head,string albumName){
    if(!search(head,albumName)){
        cout<<"🚨Album "<<albumName<<" doesnot exist";
    }
    Album*temp=head;
    Album*prev=nullptr;
    while(temp->name!=albumName && temp!=NULL){
        prev=temp;
        temp=temp->next;
    }
    if(temp==head){
        temp=head;
        return;
    }
    prev->next=temp->next;
    cout<<"❌Deleted Successfully";
    free(temp);

}

void display(Album*head){
    Album*temp=head; //filhal pointing at the first element
    cout<<"\n 🎶 Taylor Swift Album List: \n";    

if(head==NULL){
    cout<<"No albums found!"<<endl;
    return;
}
while(temp!=NULL){
    cout<<"🎧 "<<temp->name<<endl;
    temp=temp->next; //move to the next album
}
}
int main(){
    Album*list=nullptr;
    string name;
    int n;
    cout<<"How many favourite albums of Taylor Swift you got? ";
    cin>>n;
    cin.ignore();

    cout<<"Enter "<<n<< " album names: \n";

    for(int i=0; i<n;i++){
        getline(cin,name);
        addAlbum(list,name);
    }
    display(list);

    //search for an album
    string searchName;
    cout<<"Enter an album to search for: ";
    getline(cin,searchName);
    if(search(list,searchName)){
        cout<<"Album found 🎉"<<endl;
    }else{
        cout<<"Can't find the album 😔"<<endl;
    }
    string albumToFind,newAlbum;
    cout<<"Enter the album after which you want to insert: ";
    getline(cin,albumToFind);
    cout<<"Enter the album you want to insert: ";
    getline(cin,newAlbum);

    insert(list,albumToFind,newAlbum);
    display(list);
    //return 0;

    string albumToDelete;
    cout<<"Enter the album you want to delete: ";
    getline(cin,albumToDelete);

    deleteAlbum(list,albumToDelete);
    display(list);
    return 0;
}
