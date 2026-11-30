#ifndef EXPRESSION_TREE_H
#define EXPRESSION_TREE_H

typedef struct Node {
    double value;              /* Used when is_operator == 0 */
    char op;                   /* Used when is_operator == 1 */
    int is_operator;
    struct Node *left;
    struct Node *right;
} Node;

/* Build a binary expression tree from an infix expression.
   Supported: decimal/integer numbers, + - * / and parentheses.
   Unary operators are not supported; write -5 as 0-5.
   Returns NULL and writes an error message if the expression is invalid. */
Node *build_expression_tree(const char *expression, char *error, int error_size);

/* Binary tree traversals */
void inorder(const Node *root);
void preorder(const Node *root);
void postorder(const Node *root);

/* Release all dynamically allocated nodes */
void free_tree(Node *root);

#endif
