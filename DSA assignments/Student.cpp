#include <iostream>
//#include "Course.cpp"
using namespace std;
 class Student{
    public:
    string seatNo;
    Student* snext;

    void addStudent(Student&*head,string seatNo){
        Student *newStudent=new Student();
        newStudent->seatNo=seatNo;
        newStudent->snext=nullptr;
        if(head==NULL){
            head=newStudent;
            return;
        }
        Student*temp=head;
        while(temp->snext!=NULL){ //you got values to traverse
            temp=temp->snext;
        }
        temp->snext=newStudent;
}
//search method
bool searchStudent(string seatNo){
    Student*temp=this;//temp and head pointing to same node
    while (temp!=nullptr){
        if(temp->seatNo==seatNo){
            return true;
        }
        temp=temp->snext;
    }
    return false;
}
//delete method
void deleteStudent(Student*head,string seatNo){
    if(!searchStudent(seatNo)){
        cout<<"🚨 Student "<<seatNo<<" not found";
    }
    Student*temp=head;
    Student*prev=nullptr;
    while(temp->seatNo!=seatNo && temp!=nullptr){
        prev=temp;
        temp=temp->snext; //keep going
    }
    if (temp==head){
        temp=head;
        return;
    }
    prev->snext=temp->snext;
    cout<<"❌Deleted Successfully";
    free(temp);
}
void displayStudent(Student*head){
    Student*temp=head;
    cout<<"\n 🏫List of Students: \n";

    if(head==NULL){
        cout<<"No students found!"<<endl;
        return;
    }
    while(temp!=nullptr){
        cout<<"🎓 "<<temp->snext<<endl;
        temp=temp->snext;
    }
    
}
};
