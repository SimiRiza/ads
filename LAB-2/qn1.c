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
    if(root == NULL) {
        return createNode(val);
    }
    if(val < root->data) {
        root->left = insertBST(root->left, val);
    } else {
        root->right = insertBST(root->right, val);
    }
    return root;
}

// ---------- SIMPLE QUEUE FOR LEVEL ORDER ----------
struct Node* queue[200];
int front = 0, rear = 0;

void enqueue(struct Node* temp) {
    queue[rear++] = temp;
}
struct Node* dequeue() {
    return queue[front++];
}


// ---------- LEVEL ORDER TRAVERSAL ----------
void levelOrder(struct Node* root) {
    if(root == NULL) return;

    enqueue(root);

    while(front != rear) {
        struct Node* current = dequeue();
        printf("%d ", current->data);

        if(current->left)
            enqueue(current->left);
        if(current->right)
            enqueue(current->right);
    }
}

int main() {
    struct Node* root = NULL;
    int x;
    
    while(scanf("%d", &x) && x > 0) {
        root = insertBST(root, x);
    }

    levelOrder(root);
    return 0;
}
