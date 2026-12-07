#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct Node {
    char op;
    double val;
    struct Node *left;
    struct Node *right;
} Node;

int divide_by_zero = 0;   

Node *create_node(char op, double val) {
    Node *n = (Node *)malloc(sizeof(Node));
    n->op = op;
    n->val = val;
    n->left = NULL;
    n->right = NULL;
    return n;
}

int is_operator(const char *t) {
    return strlen(t) == 1 && strchr("+-*/", t[0]) != NULL;
}

int is_number(const char *t) {
   
    if (isdigit((unsigned char)t[0]) || t[0] == '.') return 1;
    if (t[0] == '-' && strlen(t) > 1) return 1;
    return 0;
}


Node *build_tree(char *expr) {
    Node *stack[100];
    int top = -1;

    char *token = strtok(expr, " \n");
    while (token != NULL) {
        if (is_operator(token)) {
            if (top < 1) {
                printf("Error: invalid expression (too many operators).\n");
                return NULL;
            }
            Node *node = create_node(token[0], 0);
            node->right = stack[top--];   
            node->left  = stack[top--];   
            stack[++top] = node;
        } else if (is_number(token)) {
            stack[++top] = create_node(0, atof(token));
        } else {
            printf("Error: invalid token '%s'.\n", token);
            return NULL;
        }
        token = strtok(NULL, " \n");
    }

    if (top != 0) {
        printf("Error: invalid expression (too many numbers).\n");
        return NULL;
    }
    return stack[0];
}


void print_node(Node *n) {
    if (n->op) printf("%c ", n->op);
    else       printf("%g ", n->val);
}


void preorder(Node *root) {
    if (root == NULL) return;
    print_node(root);
    preorder(root->left);
    preorder(root->right);
}


void inorder(Node *root) {
    if (root == NULL) return;
    if (root->op) printf("( ");
    inorder(root->left);
    print_node(root);
    inorder(root->right);
    if (root->op) printf(") ");
}


void postorder(Node *root) {
    if (root == NULL) return;
    postorder(root->left);
    postorder(root->right);
    print_node(root);
}


double evaluate(Node *root) {
    if (root->op == 0) return root->val;  

    double a = evaluate(root->left);
    double b = evaluate(root->right);

    switch (root->op) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/':
            if (b == 0) { divide_by_zero = 1; return 0; }
            return a / b;
    }
    return 0;
}


void free_tree(Node *root) {
    if (root == NULL) return;
    free_tree(root->left);
    free_tree(root->right);
    free(root);
}

int main(void) {
    char expr[200];

    printf(" Expression Tree Calculator \n");
    printf("Enter a POSTFIX expression (separate with spaces).\n");
    printf("Example: 3 4 + 2 *\n\n");
    printf("Expression: ");
    fgets(expr, sizeof(expr), stdin);

    Node *root = build_tree(expr);
    if (root == NULL) return 1;

    printf("\nPreorder  (Prefix) : "); preorder(root);  printf("\n");
    printf("Inorder   (Infix)  : "); inorder(root);   printf("\n");
    printf("Postorder (Postfix): "); postorder(root); printf("\n");

    double result = evaluate(root);
    if (divide_by_zero) printf("\nError: division by zero.\n");
    else                printf("\nResult = %g\n", result);

    free_tree(root);
    return 0;
}
