// 5 17 91 56 42 7 56
// Output 1 :
// Pre-order traversal before deletion: 56 17 7 42 91 
// Pre-order traversal after deletion: 17 7 91 42 
#include <stdio.h>
#include <stdlib.h>
typedef struct Node {
    int data,h;
    struct Node* left;
    struct Node* right;
} n;
n* create(int val){
    n* newnode = (n*)malloc(sizeof(n));
    newnode->data = val;
    newnode->left = NULL;
    newnode->right = NULL;
    newnode->h=1;
    return newnode;
}
int getht(n* node){
    return node? node->h : 0;
}
int getbal(n* node){
    return node ? getht(node->left) - getht(node->right) : 0;
}
int max(int a, int b){
    return (a > b) ? a : b;
}
void updateht(n* root){
    if(root==NULL) return ;
    root->h = 1 + max(getht(root->left),getht(root->right));
}
n* findmin(n* root){
    while(root && root->left!=NULL){
        root = root->left;
    }
    return root;
}
n* rightrot(n* y){
    n* x = y->left;
    n* t2 = x->right;
    x->right = y;
    y->left = t2;
    updateht(y);
    updateht(x);
    return x;
}
n* leftrot(n* x){
    n* y = x->right;
    n* t2 = y->left;
    y->left = x;
    x->right = t2;
    updateht(y);
    updateht(x);
    return y;
}
void preorder(n* root){
    if(root==NULL) return;
    printf("%d ",root->data);
    preorder(root->left);
    preorder(root->right);
}
n* rebalance(n* root){
    int bal = getbal(root);
    if(bal>1){
        if(getbal(root->left)>=0)
    return rightrot(root);
    else{
        root->left = leftrot(root->left);
        return rightrot(root);
    }
    }
        if(bal<-1){
        if(getbal(root->right)<=0)
    return leftrot(root);
    else{
        root->right = rightrot(root->right);
        return leftrot(root);
    }
    }
    return root;
}
n* insert(n* root , int key){
    if(root==NULL) return create(key);
    if(key<root->data)
    root->left = insert(root->left,key);
    else {
    root->right = insert(root->right,key);
    }
    updateht(root);
    return rebalance(root);
}
n* delete(n* root , int key){ 
    if(key<root->data)
    root->left = delete(root->left,key);
    else if(key>root->data){ 
    root->right = delete(root->right,key);
    }
    else {
        if(root->left==NULL){
            n* temp =root->right;
            free(root);
            return temp;
        }
         if(root->right==NULL){
            n* temp =root->left;
            free(root);
            return temp;
        }
        n* temp = findmin(root->right);
        root->data = temp->data;
        root->right = delete(root->right,root->data);
    }
    updateht(root);
    root = rebalance(root);
    return root;
}
int main(){
    n* root = NULL;
    int num,key;
    scanf("%d",&num);
    for(int i=0;i<num;i++){
        int val;
        scanf("%d",&val);
        root = insert(root,val);
    }
    scanf("%d",&key);
    printf("Pre-order traversal before deletion: ");
    preorder(root);
    printf("\n");
    root = delete(root,key);
    printf("Pre-order traversal after deletion: ");
    preorder(root);
    printf("\n");
}
