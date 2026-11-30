#include "expression_tree.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STACK_CAPACITY 512

typedef struct {
    Node *items[STACK_CAPACITY];
    int top;
} NodeStack;

typedef struct {
    char items[STACK_CAPACITY];
    int top;
} OperatorStack;

static int push_node(NodeStack *stack, Node *node) {
    if (stack->top >= STACK_CAPACITY - 1) return 0;
    stack->items[++stack->top] = node;
    return 1;
}

static Node *pop_node(NodeStack *stack) {
    if (stack->top < 0) return NULL;
    return stack->items[stack->top--];
}

static int push_operator(OperatorStack *stack, char op) {
    if (stack->top >= STACK_CAPACITY - 1) return 0;
    stack->items[++stack->top] = op;
    return 1;
}

static char pop_operator(OperatorStack *stack) {
    if (stack->top < 0) return '\0';
    return stack->items[stack->top--];
}

static char peek_operator(const OperatorStack *stack) {
    if (stack->top < 0) return '\0';
    return stack->items[stack->top];
}

static int precedence(char op) {
    if (op == '*' || op == '/') return 2;
    if (op == '+' || op == '-') return 1;
    return 0;
}

static int is_operator_char(char ch) {
    return ch == '+' || ch == '-' || ch == '*' || ch == '/';
}

static Node *make_number(double value) {
    Node *node = (Node *)malloc(sizeof(Node));
    if (!node) return NULL;
    node->value = value;
    node->op = '\0';
    node->is_operator = 0;
    node->left = node->right = NULL;
    return node;
}

static Node *make_operator(char op, Node *left, Node *right) {
    Node *node = (Node *)malloc(sizeof(Node));
    if (!node) return NULL;
    node->value = 0;
    node->op = op;
    node->is_operator = 1;
    node->left = left;
    node->right = right;
    return node;
}

void free_tree(Node *root) {
    if (root != NULL) {
        free_tree(root->left);
        free_tree(root->right);
        free(root);
    }
}

static int reduce_once(NodeStack *values, OperatorStack *operators) {
    if (values->top < 1 || operators->top < 0) return 0;

    Node *right = pop_node(values);
    Node *left = pop_node(values);
    char op = pop_operator(operators);
    Node *parent = make_operator(op, left, right);

    if (!parent) {
        free_tree(left);
        free_tree(right);
        return 0;
    }
    if (!push_node(values, parent)) {
        free_tree(parent);
        return 0;
    }
    return 1;
}

static void set_error(char *error, int size, const char *message) {
    if (error && size > 0) {
        snprintf(error, (size_t)size, "%s", message);
    }
}

Node *build_expression_tree(const char *expression, char *error, int error_size) {
    NodeStack values = {.top = -1};
    OperatorStack operators = {.top = -1};
    const char *p = expression;
    int expecting_operand = 1;

    if (error && error_size > 0) error[0] = '\0';
    if (!expression) {
        set_error(error, error_size, "No expression was provided.");
        return NULL;
    }

    while (*p) {
        if (isspace((unsigned char)*p)) {
            ++p;
            continue;
        }

        if (isdigit((unsigned char)*p) || *p == '.') {
            char *end = NULL;
            double number;

            if (!expecting_operand) {
                set_error(error, error_size, "Missing operator between operands.");
                goto failure;
            }

            number = strtod(p, &end);
            if (end == p || end == NULL) {
                set_error(error, error_size, "Invalid number.");
                goto failure;
            }

            Node *leaf = make_number(number);
            if (!leaf) {
                set_error(error, error_size, "Memory allocation failed.");
                goto failure;
            }
            if (!push_node(&values, leaf)) {
                free_tree(leaf);
                set_error(error, error_size, "Expression is too large.");
                goto failure;
            }
            p = end;
            expecting_operand = 0;
        } else if (*p == '(') {
            if (!expecting_operand) {
                set_error(error, error_size, "Missing operator before '('.");
                goto failure;
            }
            if (!push_operator(&operators, '(')) {
                set_error(error, error_size, "Expression is too large.");
                goto failure;
            }
            ++p;
        } else if (*p == ')') {
            if (expecting_operand) {
                set_error(error, error_size, "Unexpected ')' or missing operand.");
                goto failure;
            }
            while (peek_operator(&operators) != '(') {
                if (operators.top < 0 || !reduce_once(&values, &operators)) {
                    set_error(error, error_size, "Mismatched parentheses or invalid expression.");
                    goto failure;
                }
            }
            pop_operator(&operators); /* discard '(' */
            ++p;
            expecting_operand = 0;
        } else if (is_operator_char(*p)) {
            char current = *p;

            if (expecting_operand) {
                set_error(error, error_size, "Operator found where an operand was expected.");
                goto failure;
            }

            while (operators.top >= 0 &&
                   peek_operator(&operators) != '(' &&
                   precedence(peek_operator(&operators)) >= precedence(current)) {
                if (!reduce_once(&values, &operators)) {
                    set_error(error, error_size, "Invalid expression.");
                    goto failure;
                }
            }
            if (!push_operator(&operators, current)) {
                set_error(error, error_size, "Expression is too large.");
                goto failure;
            }
            ++p;
            expecting_operand = 1;
        } else {
            set_error(error, error_size, "Unsupported character in expression.");
            goto failure;
        }
    }

    if (expecting_operand) {
        set_error(error, error_size, "Expression ends with an operator or is empty.");
        goto failure;
    }

    while (operators.top >= 0) {
        if (peek_operator(&operators) == '(') {
            set_error(error, error_size, "Mismatched parentheses.");
            goto failure;
        }
        if (!reduce_once(&values, &operators)) {
            set_error(error, error_size, "Invalid expression.");
            goto failure;
        }
    }

    if (values.top != 0) {
        set_error(error, error_size, "Invalid expression.");
        goto failure;
    }

    return pop_node(&values);

failure:
    while (values.top >= 0) free_tree(pop_node(&values));
    return NULL;
}

void inorder(const Node *root) {
    if (!root) return;
    if (root->is_operator) printf("(");
    inorder(root->left);
    if (root->is_operator) printf(" %c ", root->op);
    else printf("%g", root->value);
    inorder(root->right);
    if (root->is_operator) printf(")");
}

void preorder(const Node *root) {
    if (!root) return;
    if (root->is_operator) printf("%c ", root->op);
    else printf("%g ", root->value);
    preorder(root->left);
    preorder(root->right);
}

void postorder(const Node *root) {
    if (!root) return;
    postorder(root->left);
    postorder(root->right);
    if (root->is_operator) printf("%c ", root->op);
    else printf("%g ", root->value);
}
