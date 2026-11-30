#ifndef EVALUATOR_H
#define EVALUATOR_H

#include "../module1_tree/expression_tree.h"

/* Returns 1 on success, 0 on division by zero or invalid tree. */
int evaluate_expression_tree(const Node *root, double *result);

#endif
