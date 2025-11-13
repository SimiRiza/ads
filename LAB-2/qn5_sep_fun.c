// Input 1 :
// 5
// Z E W T Y
// Output 1 :
// Inorder traversal: E T W Y Z 
#include <stdio.h>
#include <stdlib.h>
typedef struct node{
    char ch;
    struct node* left;
    struct node* right; 
}n;
n* create(char c){
    n* nn = (n*)malloc(sizeof(n));
    nn->left= nn->right= NULL;
    nn->ch= c;
    return nn;
}
n* bst(n* root ,char c){
    if(root==NULL){
        return create(c);
    }
    if(c<root->ch){
        root->left = bst(root->left,c);
    }
    else{
        root->right = bst(root->right,c);
    }
    return root;
}
void in(n* r){
    if(r==NULL){
        return;
    }
    in(r->left);
    printf("%c ", r->ch);
    in(r->right);
}
char findmin(n* root){
    while(root->left!=NULL){
        root= root->left;
    }
    return root->ch;
}

char findmax(n* root){
    while(root->right!=NULL){
        root= root->right;
    }
    return root->ch;
}
int main(){
    int num; scanf("%d",&num);
    n* r = NULL;
    for(int i=0;i<num;i++){
        char c; scanf(" %c",&c);
        r = bst(r,c);
    }
    printf("Minimum character: %c\n", findmin(r));
    printf("Maximum character: %c\n", findmax(r));
  
}