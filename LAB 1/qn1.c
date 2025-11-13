#include<stdio.h>
#include<stdlib.h>
struct n{
    int v; struct n* l; struct n*r;
};
struct n* create(int x){
    struct n* nn= (struct n*) malloc(sizeof(struct n));
    nn->v=x; nn->l=nn->r=NULL;
    return nn;
}
struct n* build(struct n* root){
    int val; scanf("%d",&val);
    if(val==-1){
        return NULL;
    }
    root = create(val);
    root->l=build(root->l);
    root->r=build(root->r);
    return root;
}

int sum(struct n* root){
    if(root==NULL){
        return 0;
    }
    return sum(root->l)+sum(root->r)+root->v;
}

void post(struct n* root){
    if(root==NULL){
        return;
    }
    post(root->l);
    post(root->r);
    printf("%d ",root->v);
}
int main(){
    struct n* root = build(root);
    printf("Postorder Traversal: ");
    post(root);
    printf("\nSum of all nodes: %d\n",sum(root));
    return 0;
}