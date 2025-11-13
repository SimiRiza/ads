// given Input 1 :
// 1 2 3 4 5 
// Output 1 :
// Preorder traversal:
// 1 2 4 5 3 

#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *left;
    struct node *right;
};
struct node* newNode(int v){
    struct node* nn =(struct node*)malloc(sizeof(struct node));
    nn->data=v;
    nn->left=nn->right=NULL;
    return nn;
}

void printPreorder(struct node* r){
    if(r==NULL){
        return;
    }
    printf("%d ",r->data);
    printPreorder(r->left);
    printPreorder(r->right);
}
int main()
{
    int arr[10];
    for (int i = 0; i < 5; i++){
    printf("enter element %d: ", i + 1);
        scanf("%d", &arr[i]);}

    struct node *root = newNode(arr[0]);
    root->left = newNode(arr[1]);
    root->right = newNode(arr[2]);
    root->left->left = newNode(arr[3]);
    root->left->right = newNode(arr[4]);

    printf("Preorder traversal:\n");
    printPreorder(root);
      return 0;
}