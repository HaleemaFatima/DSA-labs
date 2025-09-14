#include <iostream>
#include "Student.cpp"
using namespace std;
class Course{
    public:
    string cname;
    Course *cnext;
    Student* slist=NULL;

    void addCourse(Course *head, string cname){
        Course* newCourse=new Course();
        newCourse->cname=cname;
        newCourse->cnext=nullptr;
        if(head==NULL){
            head=newCourse;
            return;
        }
        Course*temp=head;
        while(temp->cnext!=NULL){
            temp=temp->cnext;
        }
        temp->cnext=newCourse;
    }
    //search method
    bool searchCourse(string cname){
        Course*temp=this;
        while(temp!=nullptr){
            if(temp->cname==cname){
                return true;
            }
            temp=temp->cnext;
        }
        return false;
    }
    //delete method
    void deleteCourse(Course*head,string cname){
        if(!searchCourse(cname)){
            cout<<"🚨Course "<<cname<<" doesnot exist";
            return;
        }
        Course*temp=head;
        Course*prev=nullptr;
        while(temp->cname!=cname && temp!=nullptr){
            prev=temp;
            temp=temp->cnext;
        }
        if(temp==head){
            temp=head;
            return;
        }
        prev->cnext=temp->cnext;
        cout<<"❌Deleted Successfully";
        free(temp);
    }
    void displayCourse(Course*head){
        Course*temp=head;
        cout<<"\n 🏫List of Courses: \n";
        if(head==nullptr){
            cout<<"No courses found"<<endl;
            return;
        }
        while(temp!=nullptr){
            cout<<"📔 "<<temp->cnext<<endl;
            temp=temp->cnext;
        }
    }
};