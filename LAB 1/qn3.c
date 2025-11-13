#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct node {
    int data;
    struct node *left;
    struct node *right;
} Node;

Node* buildTree(int arr[], int n, int i) {
    if(i >= n) 
        return NULL;
    Node* root = (Node*)malloc(sizeof(Node));
    root->data = arr[i];
    root->left  = buildTree(arr, n, 2*i + 1);
    root->right = buildTree(arr, n, 2*i + 2);
    return root;
}

void inorder(Node* root) {
    if(!root) return;
    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
}

// Store level of each array index
int levelArr[30];

int main() {
    int n;
    scanf("%d",&n);
    
    int arr[30];
    for(int i=0;i<n;i++)
        scanf("%d",&arr[i]);

    // Calculate level of each index in array
    // level of index i = floor(log2(i+1))
    for(int i=0;i<n;i++)
        levelArr[i] = (int)floor(log2(i+1));

    // Reverse every alternate level (i.e., level 1, 3, 5, ...)
    for(int level = 1; ; level += 2){
        int L = -1, R = -1;

        for(int i=0;i<n;i++){
            if(levelArr[i] == level){
                if(L == -1) L = i;
                R = i;
            }
        }

        if(L == -1) break;   // no more nodes at this level

        while(L < R){
            int temp = arr[L];
            arr[L] = arr[R];
            arr[R] = temp;
            L++; R--;
        }
    }

    // Build modified tree
    Node* root = buildTree(arr, n, 0);

    // Print inorder
    inorder(root);
    return 0;
}
