#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *left, *right;
    int lthread, rthread;
};

struct Node* head;

struct Node* newNode(int x) {
    struct Node* n = malloc(sizeof(struct Node));
    n->data = x;
    n->left = n->right = NULL;
    n->lthread = n->rthread = 1;
    return n;
}

void insert(int x) {
    struct Node* ptr = head->left;
    struct Node* parent = head;
    while (ptr != head) {
        if (x == ptr->data) return;
        parent = ptr;
        if (x < ptr->data) {
            if (!ptr->lthread) ptr = ptr->left;
            else break;
        } else {
            if (!ptr->rthread) ptr = ptr->right;
            else break;
        }
    }
    struct Node* n = newNode(x);
    if (parent == head) {
        n->left = n->right = head;
        head->left = n;
        head->lthread = 0;
    } else if (x < parent->data) {
        n->left = parent->left;
        n->right = parent;
        parent->left = n;
        parent->lthread = 0;
    } else {
        n->right = parent->right;
        n->left = parent;
        parent->right = n;
        parent->rthread = 0;
    }
}

struct Node* inorderSucc(struct Node* n) {
    if (n->rthread) return n->right;
    n = n->right;
    while (!n->lthread) n = n->left;
    return n;
}

void inorder() {
    struct Node* n = head;
    while (1) {
        n = inorderSucc(n);
        if (n == head) break;
        printf("%d ", n->data);
    }
}

int main() {
    head = newNode(0);
    head->left = head->right = head;
    head->rthread = 0;
    int n, i, x;
    printf("Enter number of nodes: ");
    scanf("%d", &n);
    for (i = 0; i < n; i++) {
        printf("Enter value: ");
        scanf("%d", &x);
        insert(x);
    }
    printf("\nInorder Traversal: ");
    inorder();
    printf("\n");
    return 0;
}