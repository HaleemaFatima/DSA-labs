#include <iostream>
#include <cctype>
#include <string>

using namespace std;

struct TreeNode
{
    int data;
    TreeNode*left, *right;
    TreeNode(int x): data(x),left(nullptr),right(nullptr){}

};

TreeNode* parse(string &s, int &i){
    int num=0;
    while (i<(int)s.size() && isdigit(s[i]))
    {
        num=num*10+(s[i++]-'0');
    }
    TreeNode *root=new TreeNode(num);

    //for LST
    if(i<(int)s.size() && s[i]=='('){
        i++;
        root->left=parse(s,i);
        i++;
    }

    //for RST
    if(i<(int)s.size() && s[i]=='('){
        i++;
        root->right=parse(s,i);
        i++;
    }
    return root;
}

TreeNode *strTree(string &s){
    int index=0; //start parsing from start
    return parse(s,index);
}
void preOrder(TreeNode* r){
    if(!r) return;

    cout<<r->data<<" ";
    preOrder(r->left);
    preOrder(r->right);
}

int main(){
    
    string str;
    cout<<"Enter a string: ";
    getline(cin,str);
    TreeNode *root=strTree(str);
    preOrder(root);

}

