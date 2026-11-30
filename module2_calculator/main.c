#include <stdio.h>
#include <string.h>

#include "../module1_tree/expression_tree.h"
#include "evaluator.h"

#define INPUT_SIZE 512

static void clear_input_line(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) { }
}

int main(void) {
    Node *root = NULL;
    char expression[INPUT_SIZE];
    char error[160];
    int choice;

    for (;;) {
        printf("\n========================================\n");
        printf("       EXPRESSION TREE CALCULATOR\n");
        printf("========================================\n");
        printf("1. Enter / build expression tree\n");
        printf("2. Display inorder traversal\n");
        printf("3. Display preorder traversal\n");
        printf("4. Display postorder traversal\n");
        printf("5. Evaluate expression\n");
        printf("6. Exit\n");
        printf("----------------------------------------\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid menu input. Exiting.\n");
            break;
        }
        clear_input_line();

        switch (choice) {
            case 1: {
                printf("Enter infix expression: ");
                if (!fgets(expression, sizeof(expression), stdin)) {
                    printf("Could not read expression.\n");
                    break;
                }
                expression[strcspn(expression, "\n")] = '\0';

                Node *new_root = build_expression_tree(expression, error, sizeof(error));
                if (!new_root) {
                    printf("Could not build tree: %s\n", error);
                } else {
                    free_tree(root);
                    root = new_root;
                    printf("Expression tree created successfully.\n");
                }
                break;
            }

            case 2:
                if (!root) printf("Please build an expression tree first.\n");
                else {
                    printf("Inorder (infix): ");
                    inorder(root);
                    printf("\n");
                }
                break;

            case 3:
                if (!root) printf("Please build an expression tree first.\n");
                else {
                    printf("Preorder (prefix): ");
                    preorder(root);
                    printf("\n");
                }
                break;

            case 4:
                if (!root) printf("Please build an expression tree first.\n");
                else {
                    printf("Postorder (postfix): ");
                    postorder(root);
                    printf("\n");
                }
                break;

            case 5:
                if (!root) {
                    printf("Please build an expression tree first.\n");
                } else {
                    double answer;
                    if (evaluate_expression_tree(root, &answer))
                        printf("Result: %g\n", answer);
                    else
                        printf("Evaluation failed: division by zero or invalid tree.\n");
                }
                break;

            case 6:
                free_tree(root);
                printf("Thank you for using the calculator!\n");
                return 0;

            default:
                printf("Please choose a number from 1 to 6.\n");
        }
    }

    free_tree(root);
    return 0;
}
