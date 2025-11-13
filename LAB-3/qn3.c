#include<stdio.h>
#include<stdlib.h>

typedef struct node{
    int data;
    int h;
    struct node *left, *right;
}n;

int height(n* r){
    if(r==NULL) return 0;
    return r->h;
}

int max(int a,int b){
    return a>b?a:b;
}

n* create(int v){
    n* nn = (n*)malloc(sizeof(n));
    nn->data=v;
    nn->left=nn->right=NULL;
    nn->h=1;
    return nn;
}

int getBal(n* r){
    if(r==NULL) return 0;
    return height(r->left)- height(r->right);
   
}

n* rightRotate(n* y){
    n* x=y->left;
    n* t2 = x->right;
    x->right =y;
    y->left =t2;
    x->h= max(height(x->left),height(x->right) )+1;
    y->h= max(height(y->left),height(y->right) )+1;
    return x;
  
}

n* leftRotate(n* x){
    n* y =x->right;
    n* t2 = y->left;
    y->left = x;
    x->right = t2;
    x->h= max(height(x->left),height(x->right) )+1;
    y->h= max(height(y->left),height(y->right) )+1;
    return y;
}

n* insert(n* r,int v){
    if(r==NULL){
        return create(v);
    }
    if(v<r->data){
        r->left = insert(r->left,v);
    }
    else {
        r->right = insert(r->right,v);
    }
    r->h= 1 + max(height(r->left), height(r->right));
    int bal = getBal(r);
    if(bal>1 && v<r->left->data){
        return rightRotate(r);
    }
    if(bal<-1 && v>r->right->data){
        return leftRotate(r);
    }
    if(bal>1 && v>r->left->data){
        r->left = leftRotate(r->left);
        return rightRotate(r);
    }
    if(bal<-1 && v<r->right->data){
        r->right = rightRotate(r->right);
        return leftRotate(r);
    }
    return r;
    
   

}


void post(n* r){
    if(!r) return;
    post(r->left);
    post(r->right);
    printf("%d ", r->data);
}

int main(){
    int num;
    scanf("%d",&num);
    n* root=NULL;

    for(int i=0;i<num;i++){
        int x;
        scanf("%d",&x);
        root = insert(root,x);
    }

    post(root);
    return 0;
}
