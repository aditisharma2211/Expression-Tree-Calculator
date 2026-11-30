# Expression Tree Calculator (C / DSA)

A terminal-based calculator built with a **binary expression tree**. It accepts an infix arithmetic expression, builds a binary tree, displays its inorder/preorder/postorder traversals, and evaluates the expression.

## DSA concepts demonstrated

Binary Expression Tree: The primary data structure used to represent the expression.
Recursion: Used to construct and evaluate the tree.
Postorder Traversal: Used to evaluate the expression by calculating the children before the parent operator.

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

