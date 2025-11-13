// Sample test cases :
// Input 1 :
// 6
// 1 2 3 4 5 8
// Output 1 :
// The binary tree is not height-
#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>
typedef struct node{
    int data;   
    struct node *left;
    struct node *right; 
}n;
n* create(int v){
    n* nn= ( n* )malloc(sizeof(n));
    nn->data=v;
    nn->left=NULL;
    nn->right=NULL;
    return nn;
}
n* insert(n* r,int v){
    if(r==NULL){
        return create(v);
    }
    if(r->data>v){
        r->left = insert(r->left,v);
    }
    else r->right= insert(r->right,v);
    return r;
}
int ht(n* r){
    if(r==NULL) return 0;
    int lh =ht(r->left);
    int rh = ht(r->right);
    return 1 + (lh>rh ? lh : rh);
}
bool isbal(n* r){
    if(r==NULL) return true;
    int lh =ht(r->left);
    int rh= ht(r->right);
    if(abs(lh-rh)>1) return false;
    return isbal(r->left)&& isbal(r->right);
}

int main(){
    int num;
    scanf("%d",&num);
    
    int arr[30];
    for(int i=0;i<num;i++){
    printf("enter element %d: ", i+1);
        scanf("%d",&arr[i]);}
        n* root = NULL; 
    for(int i=0;i<num;i++){
        root=insert(root,arr[i]);
    }
    if(isbal(root)){
        printf("The binary tree is height-balanced\n");
    }
    else{
        printf("The binary tree is not height-balanced\n");
    }


}
