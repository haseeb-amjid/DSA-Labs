#include <iostream>
using namespace std;
struct Node{
    int key;
    Node* left;
    Node* right;
    int height;
};
Node* newNode(int key){
    Node* node=new Node();
    node->key=key;
    node->left=nullptr;
    node->right=nullptr;
    node->height=1;
    return node;
}
int height(Node* n){
    if(n==nullptr) return 0;
    return n->height;
}
int maxInt(int a,int b){
    return (a>b)?a:b;
}
int getBalance(Node* n){
    if(n==nullptr) return 0;
    return height(n->left)-height(n->right);
}
Node* rightRotate(Node* y){
    Node* x=y->left;
    Node* T2=x->right;
    x->right=y;
    y->left=T2;
    y->height=maxInt(height(y->left),height(y->right))+1;
    x->height=maxInt(height(x->left),height(x->right))+1;
    return x;
}
Node* leftRotate(Node* x){
    Node* y=x->right;
    Node* T2=y->left;
    y->left=x;
    x->right=T2;
    x->height=maxInt(height(x->left),height(x->right))+1;
    y->height=maxInt(height(y->left),height(y->right))+1;
    return y;
}
Node* insert(Node* node,int key){
    if(node==nullptr) return newNode(key);
    if(key<node->key) node->left=insert(node->left,key);
    else if(key>node->key) node->right=insert(node->right,key);
    else return node;
    node->height=1+maxInt(height(node->left),height(node->right));
    int balance=getBalance(node);
    if(balance>1 && key<node->left->key) return rightRotate(node);
    if(balance<-1 && key>node->right->key) return leftRotate(node);
    if(balance>1 && key>node->left->key){
        node->left=leftRotate(node->left);
        return rightRotate(node);
    }
    if(balance<-1 && key<node->right->key){
        node->right=rightRotate(node->right);
        return leftRotate(node);
    }
    return node;
}
Node* minValueNode(Node* node){
    Node* current=node;
    while(current->left!=nullptr) current=current->left;
    return current;
}
Node* deleteNode(Node* root,int key){
    if(root==nullptr) return root;
    if(key<root->key) root->left=deleteNode(root->left,key);
    else if(key>root->key) root->right=deleteNode(root->right,key);
    else{
        if((root->left==nullptr)||(root->right==nullptr)){
            Node* temp=root->left?root->left:root->right;
            if(temp==nullptr){
                temp=root;
                root=nullptr;
            }
            else *root=*temp;
            delete temp;
        }
        else{
            Node* temp=minValueNode(root->right);
            root->key=temp->key;
            root->right=deleteNode(root->right,temp->key);
        }
    }
    if(root==nullptr) return root;
    root->height=1+maxInt(height(root->left),height(root->right));
    int balance=getBalance(root);
    if(balance>1 && getBalance(root->left)>=0) return rightRotate(root);
    if(balance>1 && getBalance(root->left)<0){
        root->left=leftRotate(root->left);
        return rightRotate(root);
    }
    if(balance<-1 && getBalance(root->right)<=0) return leftRotate(root);
    if(balance<-1 && getBalance(root->right)>0){
        root->right=rightRotate(root->right);
        return leftRotate(root);
    }
    return root;
}
int countNodes(Node* root){
    if(root==nullptr) return 0;
    return 1+countNodes(root->left)+countNodes(root->right);
}
void inorderCollect(Node* root,int* arr,int& idx){
    if(root==nullptr) return;
    inorderCollect(root->left,arr,idx);
    arr[idx]=root->key;
    idx++;
    inorderCollect(root->right,arr,idx);
}
void printTree(Node* root,int space){
    if(root==nullptr) return;
    space+=6;
    printTree(root->right,space);
    cout<<endl;
    for(int i=6;i<space;i++) cout<<" ";
    cout<<root->key<<endl;
    printTree(root->left,space);
}
int* getTopK(Node* root,int k,int criterion,int& resultSize){
    int total=countNodes(root);
    if(k>total) k=total;
    int* arr=new int[total];
    int idx=0;
    inorderCollect(root,arr,idx);
    int* result=new int[k];
    if(criterion==2){
        for(int i=0;i<k;i++) result[i]=arr[i];
    }
    else{
        int pos=0;
        for(int i=total-1;i>=total-k;i--){
            result[pos]=arr[i];
            pos++;
        }
    }
    delete[] arr;
    resultSize=k;
    return result;
}
int main(){
    Node* root=nullptr;
    int n;
    cout<<"Enter number of elements to insert into AVL tree: ";
    cin>>n;
    for(int i=0;i<n;i++){
        int val;
        cout<<"Enter element "<<i+1<<": ";
        cin>>val;
        root=insert(root,val);
        cout<<"Tree after inserting "<<val<<":"<<endl;
        printTree(root,0);
    }
    int choice,k;
    cout<<"Select criterion for top k elements (1-Maximum 2-Minimum 3-Sum): ";
    cin>>choice;
    cout<<"Enter value of k: ";
    cin>>k;
    int resultSize;
    int* topK=getTopK(root,k,choice,resultSize);
    if(choice==3){
        int sum=0;
        for(int i=0;i<resultSize;i++) sum+=topK[i];
        cout<<"Top "<<resultSize<<" elements (largest values considered for sum): ";
        for(int i=0;i<resultSize;i++) cout<<topK[i]<<" ";
        cout<<endl;
        cout<<"Sum of top "<<resultSize<<" elements: "<<sum<<endl;
    }
    else{
        cout<<"Top "<<resultSize<<" elements: ";
        for(int i=0;i<resultSize;i++) cout<<topK[i]<<" ";
        cout<<endl;
    }
    cout<<"Deleting top "<<resultSize<<" elements from the tree:"<<endl;
    for(int i=0;i<resultSize;i++){
        root=deleteNode(root,topK[i]);
        cout<<"Tree after deleting "<<topK[i]<<":"<<endl;
        printTree(root,0);
    }
    delete[] topK;
    return 0;
}