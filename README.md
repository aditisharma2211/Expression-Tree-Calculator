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

## Project structure

```text
expression_tree_calculator/
├── module1_tree/
│   ├── expression_tree.h
│   └── expression_tree.c
├── module2_calculator/
│   ├── evaluator.h
│   ├── evaluator.c
│   └── main.c
├── Makefile
├── .gitignore
└── README.md
```

## Compile and run

### GCC (Linux / macOS / Git Bash)

```bash
gcc -std=c11 -Wall -Wextra -pedantic module1_tree/expression_tree.c module2_calculator/evaluator.c module2_calculator/main.c -o expression_calculator
./expression_calculator
```

### Windows PowerShell / CMD

```bash
gcc -std=c11 -Wall -Wextra -pedantic module1_tree/expression_tree.c module2_calculator/evaluator.c module2_calculator/main.c -o expression_calculator.exe
.\expression_calculator.exe
```

Or use `make` if Make is installed:

```bash
make
make run
```

## Example run

Input expression:

```text
(5+3)*(8-2)
```

Expected traversals and result:

```text
Inorder (infix): ((5 + 3) * (8 - 2))
Preorder (prefix): * + 5 3 - 8 2
Postorder (postfix): 5 3 + 8 2 - *
Result: 48
```

## Suggested two-commit GitHub workflow

The folders are arranged so you can push the project in two meaningful stages.

### Commit 1 — Binary tree module

Add only the first module:

```bash
git add module1_tree/
git commit -m "Add expression tree construction and traversals"
git push
```

This commit contains the binary-tree node structure, infix parsing/tree construction, and inorder/preorder/postorder traversals.

### Commit 2 — Calculator module

Add the calculator/evaluation module and project documentation:

```bash
git add module2_calculator/ README.md Makefile .gitignore
git commit -m "Add expression evaluation and terminal calculator"
git push
```

This commit adds recursive evaluation, the interactive terminal menu, build instructions, and documentation.

> If this is a new GitHub repository, initialize Git and create/connect the remote repository before the first push. If you already have a repository, extract this project into it before following the two commits.

## Complexity

Let `n` be the number of tokens in the expression.

| Operation | Time complexity |
|---|---:|
| Build expression tree | O(n) |
| Inorder traversal | O(n) |
| Preorder traversal | O(n) |
| Postorder traversal | O(n) |
| Evaluate expression | O(n) |

The tree and the parsing stacks use O(n) space in the worst case.
