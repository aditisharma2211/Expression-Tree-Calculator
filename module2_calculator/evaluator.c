#include "evaluator.h"

int evaluate_expression_tree(const Node *root, double *result) {
    double left_value, right_value;

    if (!root || !result) return 0;

    if (!root->is_operator) {
        *result = root->value;
        return 1;
    }

    if (!evaluate_expression_tree(root->left, &left_value) ||
        !evaluate_expression_tree(root->right, &right_value)) {
        return 0;
    }

    switch (root->op) {
        case '+': *result = left_value + right_value; return 1;
        case '-': *result = left_value - right_value; return 1;
        case '*': *result = left_value * right_value; return 1;
        case '/':
            if (right_value == 0.0) return 0;
            *result = left_value / right_value;
            return 1;
        default: return 0;
    }
}
