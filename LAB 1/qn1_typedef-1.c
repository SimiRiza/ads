#include <stdio.h>
#include <stdlib.h>
typedef struct n
{
    int v;
    struct n *l;
    struct n *r;
} n;
n *create(int x)
{
    n *nn = (n *)malloc(sizeof(struct n));
    nn->v = x;
    nn->l = nn->r = NULL;
    return nn;
}
n *build(n *root)
{
    int val;
    scanf("%d", &val);
    if (val == -1)
    {
        return NULL;
    }
    root = create(val);
    root->l = build(root->l);
    root->r = build(root->r);
    return root;
}

int sum(n *root)
{
    if (root == NULL)
    {
        return 0;
    }
    return sum(root->l) + sum(root->r) + root->v;
}

void post(n *root)
{
    if (root == NULL)
    {
        return;
    }
    post(root->l);
    post(root->r);
    printf("%d ", root->v);
}
int main()
{
    n *root = build(root);
    printf("Postorder Traversal: ");
    post(root);
    printf("\nSum of all nodes: %d\n", sum(root));
    return 0;
}