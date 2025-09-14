#include <iostream>
#include <algorithm>
using namespace std;

int seqNum= 0;
#define MAX_SIZE 25

struct task
{
    string taskName;
    int prior;
    int seqNo;
    task(string x=" ",int y=0):taskName(x),prior(y),seqNo(0){}
};
task tasks[MAX_SIZE];
void enqueue (task t,int &size)
   
{
    t.seqNo=seqNum++; //now that we have input increment the specific order number
    tasks[size]=t; //basicaly entering the element at the end the whole work would be done on the array of heap
    size++;
    
    int i=size-1;
    while(i>0){
        int parent=(i-1)/2;
        if(tasks[parent].prior<tasks[i].prior || tasks[parent].prior==tasks[i].prior && tasks[parent].seqNo<tasks[i].seqNo){
            swap(tasks[parent],tasks[i]);
            i=parent;
        }else{
            break;
        }
    }

}
void downHeapify(int size){
    for (int i=0; i<size;i++){
        int parent=i;
        int Lchild=(2*i)+1;
        int Rchild=(2*i)+2;
        
        if(Lchild < size && tasks[parent].prior<tasks[Lchild].prior){
            swap(tasks[Lchild],tasks[parent]);
        }else if(Rchild < size && tasks[parent].prior<tasks[Rchild].prior){
            swap(tasks[Rchild],tasks[parent]);
        }
    }
    }
task dequeue(int& size){
        task top=tasks[0];
        swap(tasks[0],tasks[size-1]);
        size--;
        downHeapify(size);
        return top;
    }
void printTasks(int size){
        for (int i=0; i<size;i++){
            cout<<tasks[i].taskName<<" "<<tasks[i].prior<<" ";
        }
        cout<<endl;
    }


int main(){
    int size;
    cout<<"Enter size of heap: ";
    cin>>size;
    string taskName;
    int prior;

    int taskCount=size;
    size=0;
    for(int i=0; i<taskCount;i++){
        cout<<"Enter your task: ";
        cin>>taskName;
        cout<<"and its priority: ";
        cin>>prior;
         task t(taskName,prior);
         enqueue(t,size);

    }
    printTasks(size);

    cout<<"You have performed this task, off your checklist";
    task completeTask=dequeue(size);
    cout<<"Task: "<<completeTask.taskName<<" "<<completeTask.prior<<endl;
    cout<<"List after task completed: ";
    printTasks(size);


}
