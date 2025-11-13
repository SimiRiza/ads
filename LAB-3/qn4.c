/*10 5 15 3 8 12 -1
Output 1 :
After inserting 10: 1
After inserting 5: 2
After inserting 15: 2
After inserting 3: 3
After inserting 8: 3
After inserting 12: 3*/
#include<stdio.h>
#include<stdlib.h>
typedef struct node{
    int data,height;
    struct node* left;
    struct node* right;}n;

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
n* newnode(int data){
    n* node=(n*)malloc(sizeof(n));
    node->data=data;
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

    

n* insert(n* node,int data){
    if(node==NULL) return newnode(data);
    if(data < node->data)
        node->left=insert(node->left,data);
    else if(data > node->data)
        node->right=insert(node->right,data);
    else
        return node;
    update_ht(node);
    return rebalance(node);
    
}
int main(){
    n* root =NULL;
    int k=2;
    while(k!=-1){
        scanf("%d",&k);
        if(k==-1) break;
        root=insert(root,k);
        printf("After inserting %d: %d\n",k,root->height);
    }
}