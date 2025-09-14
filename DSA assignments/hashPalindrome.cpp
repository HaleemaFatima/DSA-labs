#include <iostream>
#include <string>
using namespace std;

int minInsertion(string &s){
    int n=s.length();
    int res=0;
    int count[26]={0};
    for(int i=0; i<n;i++){
        count[s[i]-'a']++;
    }
    for(int i=0; i<26;i++){
        if(count[i]%2==1)
        res++;
    }
    return (res==0)?0 : res-1;
}
int main(){
    string str;
    cout<<"Enter a string: ";
    cin>>str;
    int result=minInsertion(str);
    cout<<"String is: "<<str;
    cout<<"The count is: "<<result;

}