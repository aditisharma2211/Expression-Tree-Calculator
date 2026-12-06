Expression Tree Calculator
A simple DSA Lab project that builds a binary expression tree from a postfix expression, prints its preorder, inorder and postorder traversals, and evaluates the result.
Implemented in both C and Python.
How It Works
The user enters a postfix expression (e.g. 3 4 + 2 *).
A stack is used to build the binary tree:
Number → push a new node onto the stack.
Operator → pop two nodes, make them the right and left children of a new operator node, push it back.
The tree is traversed in three ways:
Traversal
Order
Gives
Preorder
Root → Left → Right
Prefix expression
Inorder
Left → Root → Right
Infix expression (with brackets)
Postorder
Left → Right → Root
Postfix expression
The tree is evaluated recursively (leaves are numbers, internal nodes are operators).
Example
Input: 3 4 + 2 *
        *
       / \
      +   2
     / \
    3   4
Output:
Preorder  (Prefix) : * + 3 4 2
Inorder   (Infix)  : ( ( 3 + 4 ) * 2 )
Postorder (Postfix): 3 4 + 2 *

Result = 14
Project Structure
expression-tree-calculator/
├── expression_tree.c    # C version
├── expression_tree.py   # Python version
└── README.md
How to Run
C
gcc expression_tree.c -o expression_tree
./expression_tree
Python (Python 3.x)
python expression_tree.py
Rules for Input
Use spaces between every number and operator.
Supported operators: +  -  *  /
Decimal and negative numbers are supported (e.g. 5.5 -2 *).
Concepts Used
Binary tree
Stack
Recursion
Preorder, Inorder and Postorder traversal
Author
Your Name – DSA Lab Project