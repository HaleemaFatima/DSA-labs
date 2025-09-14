#include <iostream>
#include "Student.cpp"
#include "Course.cpp"

using namespace std;

int main(){
    Course *clist=nullptr;
    int choice,n;
    string cname,sno;
    //Course* cNode=clist; //fancy version of temp
    

    while(true){
        cout << "\n🏫 Course Management System 🏫\n";
        cout<<"\n Choose among the options: \n";
        cout << "1. Add Course\n";
        cout << "2. Add Student to Course \n";
        cout << "3. Search Course\n";
        cout << "4. Search Student in Course \n";
        cout << "5. Search a Student \n";
        cout << "6. Delete a course \n";
        cout << "7. Delete Student from Course\n";
        cout << "8. Delete Student \n";
        cout << "9. Print All Courses\n";
        cout << "10. Print Students of a Course\n";
        cout << "11. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        switch (choice)
        {
        case 1: {//Add a course
            cout<<"How many courses you want to add?"<<endl;
            cin>>n;
            cin.ignore();
            cout<<"Enter "<<n<<" courses: \n";
            for(int i=0; i<n;i++){
            getline(cin,cname);
            clist->addCourse(clist,cname);
            }
            break;
        }


        case 2: { //Add student in a course
            cout<<"In which course you want to enroll?";
            getline(cin,cname);
            Course* cNode=clist;

            while(cNode!=nullptr){
                if(cNode->cname==cname){
                    break;
                }
                cNode=cNode->cnext;
            }
            if(cNode==nullptr){
                cout<<"Course not found!";
                break;
            }
            cout<<"Enter seat number of student: ";
            getline(cin,sno);
            if(cNode->slist==nullptr){
                cNode->slist=new Student();
            }

            cNode->slist->addStudent(cNode->slist,sno);
            cout<<"✅Student "<<sno<<" added to "<<cname<<" successfully!\n";
            break;
        }


        case 3: {//Search course
            cout<<"Enter the course you want to search: ";
            cin>>cname;
            if(!clist->searchCourse(cname)){
                cout<<"❌ Course not found";
            }else{
                cout<<"✅ Course found successfully";
            }
            break;
        }


        case 4: {//Search student in a course
            cout<<"Enter the name of the course you want to search in? ";
            getline(cin,cname);
            cin.ignore();

           Course*cNode=clist;
            while(cNode!=nullptr){
                if(cNode->cname==cname){
                    break;
                }
                cNode=cNode->cnext;

            }
            if(cNode==nullptr){
                cout<<"Course not found";
                break;
            }
            cout<<"Enter the seat number of student you want to search: ";
            cin>>sno;
            if(cNode->slist==NULL){
                cout<<"No students enrolled";
                break;
            }
            if(!cNode->slist->searchStudent(sno)){
                cout<<"❌Student not found";
            }else{
                cout<<"✅Student "<<sno<<" found in course "<<cname<<" successfully";
            }
            break;
        }

            
        case 5: {//Search student all over
            cout<<"Enter the seat number of student you want to search: ";
            getline(cin,sno);
            cin.ignore();
            bool found=false;

            Course* cNode=clist;
            while(cNode!=nullptr){
                Student* sNode=cNode->slist;
                while(sNode!=nullptr){
                    if(sNode->seatNo==sno){
                        found =true;
                        cout<<"✅Student with "<<sno<<" found in course "<<cNode->cname;
                    }
                        sNode=sNode->snext;
                    }
                    cNode=cNode->cnext;
                }
            if(!found){
                cout<<"No such student exist";
            }
        }
            
        case 6: {//Delete course
        cout<<"Enter the course you want to delete: ";
        getline(cin,cname);
        cin.ignore();

        Course* cNode=clist;
        Course* prevNode=nullptr;
        while (cNode!=nullptr && cNode->cname!=cname){
            cNode=cNode->cnext;
            
        }
        if(cNode==nullptr){
            cout<<"Course not found";
            break;
        }
        //Deleting students
        Student* sNode = cNode->slist;
        if(sNode==nullptr){
            cout<<"No students to delete from this course";
        }else{
        while (sNode != nullptr) {
            Student* tempStudent = sNode;
            cout << "Deleting student: " << tempStudent->seatNo << endl;
            sNode = sNode->snext;
            delete tempStudent;
        }
    }
        cNode->deleteCourse(clist,cname);
        cout<<"✅Course "<<cname<<" and all its students deleted successfully!";
        break;
}
        
        case 7:{ //Delete student from course
        cout<<"Enter the name of the course you want to delete from: ";
        getline(cin,cname);
        //checking course existance
        Course* cNode=clist;
        if(!cNode->searchCourse(cname)){
            cout<<"Course not found";
            break;
        }
        if(cNode->slist==nullptr){
            cout<<"No students enrolled in this course";
            break;
        }
        cout<<"Enter the seat number of student you want to delete: ";
        getline(cin,sno);
        cin.ignore();
        Student* sNode = cNode->slist;
        if(!sNode->searchStudent(sno)){
            cout<<"Student not found!";
            break;
        }
    
            cout << "Deleting student: "<<sno<<"...." << endl;
            sNode->deleteStudent(cNode->slist,sno);
            cout<<"Student "<<sno<<" deleted from "<<cname<<"successfully";
            break;
        
            }
        case 8: {// Delete student from all courses
            cout << "Enter the seat number of the student you want to delete from all courses: ";
            getline(cin, sno);

            bool find = false; 

            Course* cNode=clist;
            while (cNode != nullptr) {
            if (cNode->slist != nullptr && cNode->slist->searchStudent(sno)) {
            cout << "Deleting student " << sno << " from course " << cNode->cname << "...." << endl;
            cNode->slist->deleteStudent(cNode->slist, sno); 
            find = true;
         }
            cNode = cNode->cnext; 
            }
            if (find) {
                cout << " Student " << sno << " removed from all enrolled courses successfully!";
            } else {
                cout << " Student " << sno << " not found in any course!";
            }
            break;
                 }
        case 9: { //print all courses
        if(clist==nullptr){
            cout<<"No courses found";
            break;
        }
        Course* cNode=clist;
        cNode->displayCourse(clist);
        break;
            }   
        case 10: {//print students of a course
        cout<<"Enter the course name: ";
        cin>>cname;
        Course* cNode=clist;
        while(cNode!=nullptr){
            if(cNode->cname==cname){
                if (cNode->slist == nullptr) {
                    cout << " No students enrolled in this course!";
                } else {
                    cNode->slist->displayStudent(cNode->slist);
                }
                break;  
            }
            cNode = cNode->cnext; 
        }
    
        
        if (cNode == nullptr) {
            cout << "❌ Course not found!";
        }
        break;
        }
        case 11: {//Exit
        cout<<"Exiting Course enrollment system";
        break;
        }
    default:{
        cout<<"Invalid request";
            break;
        }
    }
    }
    return 0;
}