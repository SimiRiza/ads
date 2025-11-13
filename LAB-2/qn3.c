// The output prints the results based on the choice.
// For choice 1, print "BST with N nodes is ready to use," where N is the number of nodes inserted.
// For choice 2, print the inorder traversal of the BST after "BST Traversal in INORDER"
// For choice 3, print the pre-order traversal of the BST after "BST Traversal in PREORDER"
// For choice 4, print the post-order traversal of the BST after "BST Traversal in POSTORDER"
// For choice 5, the program exits.
// If the choice is greater than 5, print "Wrong choice".
#include <stdio.h>
#include <stdlib.h>
typedef struct node{
    int data;
    struct node* left;
    struct node* right;
}n;
n* createNode(int val){
    n* newNode = (n*)malloc(sizeof(n));
    newNode->data= val;
    newNode->left= newNode->right= NULL;
    return newNode;
}
n* insertBST(n* root, int val){
    if(root==NULL){
        return createNode(val);
    }
    if(val<root->data){
        root->left = insertBST(root->left,val);
    }
    else {
        root->right= insertBST(root->right,val);
    }
    return root;
}
void inor(n* root){
    if(root==NULL){
        return;
    }
    inor(root->left);
    printf("%d ", root->data);
    inor(root->right);
}
void pre(n* root){
    if(root==NULL){
        return;
    }
    printf("%d ", root->data);
    pre(root->left);
    pre(root->right);
}
void post(n* root){
    if(root==NULL){
        return;
    }
    post(root->left);
    post(root->right);
    printf("%d ", root->data);
}
int main(){
    int num, val,c=0;
    n* root = NULL;
    
    while(1){
        scanf("%d",&c);
        switch(c){
            case 1: root =NULL; scanf("%d", &num);
                    for(int i=0;i<num;i++){
                    scanf("%d",&val);
                    root = insertBST(root,val);
                    } printf("BST with %d nodes is ready to use\n",num);
                     break;  
            case 2: printf("BST Traversal in INORDER\n");
                    inor(root);
                    printf("\n");
                    break;
            case 3: printf("BST Traversal in PREORDER\n");
                    pre(root);
                    printf("\n");
                    break;
            case 4: printf("BST Traversal in POSTORDER\n");
                    post(root);
                    printf("\n");
                    break;
            case 5: exit(0);
                    break;
            default: printf("Wrong choice\n");
        }
    }

}
    
