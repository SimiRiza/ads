#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* left;
    struct Node* right;
};

struct Node* createNode(int val) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = val;
    newNode->left = newNode->right = NULL;
    return newNode;
}

struct Node* insertBST(struct Node* root, int val) {
    if(root == NULL)
        return createNode(val);

    if(val < root->data)
        root->left = insertBST(root->left, val);
    else
        root->right = insertBST(root->right, val);

    return root;
}

void inorder(struct Node* root) {
    if(root == NULL) return;
    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
}

struct Node* findMin(struct Node* r){
    struct Node* curr = r->left;
    while(curr && curr->left!=NULL){
        curr= curr->left;
    }
    return curr;
} 

struct Node* delete(struct Node* r, int key){
    if(r==NULL)
    return r;
    if(key<r->data){
        r->left= delete(r->left,key);
    }
    else if(key>r->data){
        r->right= delete(r->right,key);
    }
    else{
    
    if(r->left==NULL){
        struct Node* temp = r->right;
        free(r);
        return temp;
    }
    if(r->right==NULL){
        struct Node* temp = r->left;
        free(r);
        return temp;
    }
    struct Node* temp = findMin(r->right);
    r->data = temp->data;
    delete(r->right,key);
    return r;   
    }
}






int main() {
    int n;
    scanf("%d", &n);

    struct Node* root = NULL;
    int val;

    for(int i = 0; i < n; i++) {
        scanf("%d", &val);
        root = insertBST(root, val);
    }
        int key;
    scanf("%d", &key);

    printf("Before deletion: ");
    inorder(root);

    root = delete(root,key);


    printf("\nAfter deletion: ");
    inorder(root);

    return 0;
}
