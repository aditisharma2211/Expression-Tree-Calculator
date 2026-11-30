# Expression Tree Calculator (C / DSA)

A terminal-based calculator built with a **binary expression tree**. It accepts an infix arithmetic expression, builds a binary tree, displays its inorder/preorder/postorder traversals, and evaluates the expression.

## DSA concepts demonstrated

- Binary tree and dynamically allocated tree nodes
- Stack-based expression-tree construction
- Inorder, preorder, and postorder traversal
- Recursive postorder-style expression evaluation
- Dynamic memory allocation (`malloc` / `free`)

## Supported input

- Numbers: integers and decimals (for example `12`, `3.5`)
- Operators: `+`, `-`, `*`, `/`
- Parentheses: `(` and `)`
- Spaces are allowed

Examples:
- `5+3*2`
- `(5+3)*(8-2)`
- `100/5-10`
- `3.5*(2+4)`

Unary operators are not supported. Enter a negative number as `0-5`, for example.

