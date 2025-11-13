/*Input 1 :
3
10 X1
5 X2
20 X3
Output 1 :
In-order traversal before deletion:
5 X2
10 X1
20 X3
In-order traversal after deletion:
10 X1
20 X3
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include<stdlib.h>
typedef struct node{
    int data,height;
    struct node* left;
    struct node* right;
    char code[32];
}n;

int getht(n* node){
    if(node==NULL) return 0;
    return node->height;
}
void update_ht(n* node){
    if(node==NULL) return ;
    int lh=getht(node->left);
    int rh= getht(node->right);
    node->height=1 + (lh>rh ? lh : rh);

}
int getbal(n* node){
    if(node==NULL) return 0;
    return getht(node->left) - getht(node->right);
}
n* newnode(int data,char* code){
    n* node=(n*)malloc(sizeof(n));
    node->data=data;
    strcpy(node->code, code);
    node->left=NULL;
    node->right=NULL;
    node->height=1;
    return node;
}
n* lef(n* x){
    n* y = x->right;
    n* t2 =y->left;
    y->left = x;
    x->right = t2;
    update_ht(x);
    update_ht(y);
    return y;
}

n* ryt(n* y){
  n* x = y->left;
  n* t2 = x->right;
    x->right = y;
    y->left = t2;
    update_ht(y);   
    update_ht(x);
    return x;
}
n* rebalance(n* node){
    int bal = getbal(node);
    if(bal>1){
        if(getbal(node->left)>=0){
            return ryt(node);
        }
        else {
            node->left=lef(node->left);
            return ryt(node);
        }
        }
        if(bal<-1){
            if(getbal(node->right)<=0){
                return lef(node);
            }
            else{
                node->right = ryt(node->right);
                return lef(node);
            }
        } return node;
    }
void inOrderTraversal(n* root) {
    if (root != NULL) {
        inOrderTraversal(root->left);
        printf("%d %s\n", root->data, root->code);
        inOrderTraversal(root->right);
    }
}
    

n* insert(n* node,int data, char* code){
    if(node==NULL) return newnode(data,code);
    if(data < node->data)
        node->left=insert(node->left,data, code);
    else if(data > node->data)
        node->right=insert(node->right,data,code);
    else
        return node;
    update_ht(node);
    return rebalance(node);
    
}
n* delMinNode(n*node){
    if(node==NULL) return node;
    
    if(node->left==NULL){
        n* temp= node->right;
        free(node);
        return temp;
    }
     node->left=delMinNode(node->left);
    update_ht(node);
    return rebalance(node);
}

int main() {
    int n1;
    if (scanf("%d", &n1)!=1) return 0;

    n* root = NULL;
    for (int i = 0; i < n1; i++) {
        int  key;
        char code[32];
        scanf("%d %31s", &key, code);
        root = insert(root, key, code);
    }

    printf("In-order traversal before deletion:\n");
    inOrderTraversal(root);

    root = delMinNode(root);

    printf("In-order traversal after deletion:\n");
    inOrderTraversal(root);

    return 0;
}