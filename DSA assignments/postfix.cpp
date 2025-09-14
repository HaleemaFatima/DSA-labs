#include <iostream>
#include <cctype>
using namespace std;
int n;
int top=0;
const int MAX_SIZE=10;
int stack[MAX_SIZE];

void push(int value);
int pop();
int main(){
string str;
//char operands []={'+','-','*','/','%'};
cout<<"Enter the string:\t ";
getline(cin,str);

for(int i=0; i<str.length();i++){ //traverse through string
    if(isdigit(str[i])){
        push(str[i]-'0'); 
    }else{
        switch (str[i]){
            case '+': {
            int op1=pop();
            int op2=pop();
            int result=op1+op2;
            push(result);
            break;
            }
             case '-': {
            int op1=pop();
            int op2=pop();
            int result=op2-op1;
            push(result);
            break;
         }
             case '*': {
            int op1=pop();
            int op2=pop();
            int result=op1*op2;
            push(result);
            break;
            }   
            case '/': {
            int op1=pop();
            int op2=pop();
            int result=op1/op2;
            push(result);
            break; 
            }
            case '%': {
            int op1=pop();
            int op2=pop();
            int result=op1%op2;
            push(result);
            break;
            }
        
        default:
            break;
        }
        
    }
    
    

}
cout<<"Result: "<<pop()<<endl;

return 0;
}
void push(int value){
    if (top==MAX_SIZE){
        cout<<"Stack overflow"<<endl;
    }else{
        stack[top++]=value;
    }
}
int pop(){
    if (top==0){
        cout<<"Stack underflow"<<endl;
        return -1;
    }else{
        return stack[--top];
    }
}
