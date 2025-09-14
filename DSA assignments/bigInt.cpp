#include <iostream>
using namespace std;

struct bigInt{
    int digit;
    bigInt*next;
    bigInt(int x):digit(x),next(nullptr){}
};

bigInt* buildBigInt(string &s){
    bigInt*head=nullptr; //starting point
    for(char c:s){
        int d=c-'0'; //converting strings into digits
        bigInt*temp=new bigInt(d); //make a new bigInt out of it
        temp->next=head; //insert st front, temp ka next is wese bhi nullptr
        head=temp;
    }
    return head; //new head 
}
bigInt* add(bigInt* i1, bigInt* i2,int carry=0){
    if(!i1 && !i2 && carry==0)
        return nullptr;
    //bigInt* result=i1+i2; cant add two pointers directly
    //bigInt* result=new bigInt(0);
    bigInt* result=new bigInt(0);
    int d1=i1? i1->digit:0; //  if (i1 != nullptr) {d1 = i1->digit;} else { d1 = 0;}
    int d2=i2? i2->digit :0; //if i2 is not null nullptr, give it the value of digit otherwise keep it 0 
    int total=d1+d2+carry;
    
    //result->digit=((i1->digit+i2->digit)%10);
    result->digit=(total%10);
     int newCarry=total/10;
    
     bigInt *next1=i1? i1->next:nullptr; //bigInt* next1;if (i1 != nullptr) {next1 = i1->next;}else {next1 = nullptr;}
     bigInt *next2=i2? i2->next:nullptr;
    result->next=add(next1,next2,newCarry);
    
    return result;
}

bigInt *subInt(bigInt*i1,bigInt*i2,int borrow=0){
    if(!i1 && !i2)
        return nullptr;
    bigInt*result=new bigInt(0);
    int d1=i1? i1->digit:0; 
    int d2=i2? i2->digit :0;
    int diff=d1-borrow-d2;
    int newBorrow=0;
    if(diff<0){
        diff+=10;
        newBorrow=1;

    }else{
        newBorrow=0;
    }
   /* if(d1<d2){
         diff=d2-d1;
    }else{
         diff=d2-d1;
  }
        if(diff<0){
         diff+=10;
         borrow=1;
         }else{
        borrow=0;
        }
        */
    result->digit=(diff);
  bigInt *next1=i1? i1->next:nullptr; //bigInt* next1;if (i1 != nullptr) {next1 = i1->next;}else {next1 = nullptr;}
  bigInt *next2=i2? i2->next:nullptr;
  
    result->next=subInt(next1,next2,newBorrow);
  
  return result;
}
bigInt* mulInt(bigInt* i1, bigInt* i2){
    if(!i1 && !i2) return nullptr;
    //bigInt* result=new bigInt(0);
    int d1=i1? i1->digit:0; 
    int d2=i2? i2->digit :0; 
    int total=d1*d2;
    bigInt*result=new bigInt(total);
    bigInt *next1=i1? i1->next:nullptr; 
    bigInt *next2=i2? i2->next:nullptr;
    result->next=mulInt(next1,next2);
    
    return result;
}
bigInt* reverseList(bigInt*head){
    bigInt*prev=nullptr;
    bigInt*curr=head;
    bigInt*next;
    //bigInt*next=curr->next;  it will only capture one value out of the loop but we wanna move forward
    if(!head) return head;
    while(curr){
        next=curr->next;
        //next=prev;  overwrites the value and it never works 
        curr->next=prev;
        //moving pointer one position aage
        prev=curr;
        curr=next;
    }
    //return head would return the first bigInt
    return prev;
}
bigInt* divInt(bigInt* i1, bigInt* i2){
    if(!i1) return nullptr;
    //bigInt* result=new bigInt(0);
    int d1=i1->digit;
    int d2=i2->digit;
    if(d2==0){
        throw invalid_argument("Division by zero");
    }
    bigInt* rev=reverseList(i1); //as division is only thing done by rhs so we need to reverse it
   
    int rem=0;
    bigInt*qHead=nullptr,*qtail=nullptr;
    for(bigInt*p=rev;p;p=p->next){
        rem=rem*10+p->digit; //do the next digit
        int qd=rem/d2; //the digit of quotient
        rem=rem%d2; //new rem
        
    //make a new list for the answer ->e.g4 5     
    bigInt* temp=new bigInt(qd);
    if(!qHead){
        //qHead=qtail=nullptr; abim gerizekalli misin? why you setting that to nullptr and then complaining nothing is showing
        qHead=qtail=temp; //if only one element make it the temp
    }else{
        qtail->next=temp;
        qtail=temp;
    }
}
return reverseList(qHead);
}
void printBigInt(bigInt*head){
    if(!head)return;
    printBigInt(head->next);
    cout<<head->digit<<" ";
    
}
int main(){
    string str1,str2;
    cout<<"Enter first string: ";
    cin>>str1;

    cout<<"Enter second string: ";
    cin>>str2;

    bigInt*i1=buildBigInt(str1);
    bigInt*i2=buildBigInt(str2);

    bigInt*result=add(i1,i2);
    cout<<"Addition: ";
    printBigInt(result);

    bigInt*diff=subInt(i1,i2);
    cout<<"Subtraction: ";
    printBigInt(diff);

    bigInt*mul=mulInt(i1,i2);
    cout<<"Multiplication: ";
    printBigInt(mul);

    bigInt* div=divInt(i1,i2);
    cout<<"Division: ";
    printBigInt(div);
}

