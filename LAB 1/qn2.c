//header
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* left;
    struct Node* right;
};
//code starts here
struct Node* create(int d){
    struct Node* nn=(struct Node*) malloc (sizeof(struct Node));
    nn->data=d;
    nn->left=nn->right=NULL;
    return nn;
}
struct Node* insertNode(struct Node* r,int d){
    if(r==NULL){
        return create(d);
    }
    if(d<r->data){
        r->left=insertNode(r->left,d);
    }
    else {
        r->right=insertNode(r->right,d);
    }

    return r;
}
int preorderTraversalAndSum(struct Node* r){
    if(r==NULL){
        return 0;
    }
    printf("%d ",r->data);
    return r->data+preorderTraversalAndSum(r->left)+preorderTraversalAndSum(r->right);
}
void deleteTree(struct Node* r){
    return;
}


// footer
int main() {
    struct Node* root = NULL;
    int n, data;
    printf("Enter number of elements: ");
    scanf("%d", &n);
    printf("Enter the elements:\n");
    for (int i = 0; i < n; i++) {
        scanf("%d", &data);
        root = insertNode(root, data);
    }

    // Print preorder traversal and calculate sum
    int sum = preorderTraversalAndSum(root);
    printf("\n%d\n", sum);

    deleteTree(root);
    return 0;
}
