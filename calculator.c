"""
Expression Tree Calculator (Python)
DSA Lab Project

Input  : a POSTFIX expression, tokens separated by spaces (e.g. 3 4 + 2 *)
Output : Preorder, Inorder, Postorder traversals and the final result
"""


class Node:
    """One node of the binary tree (holds a number or an operator)."""

    def __init__(self, value):
        self.value = value
        self.left = None
        self.right = None


OPERATORS = ["+", "-", "*", "/"]


def build_tree(expression):
    """Build the expression tree from a postfix expression using a stack."""
    stack = []

    for token in expression.split():
        if token in OPERATORS:
            if len(stack) < 2:
                raise ValueError("Invalid expression (too many operators)")
            node = Node(token)
            node.right = stack.pop()   # pop right operand first
            node.left = stack.pop()    # then left operand
            stack.append(node)
        else:
            try:
                stack.append(Node(float(token)))
            except ValueError:
                raise ValueError(f"Invalid token '{token}'")

    if len(stack) != 1:
        raise ValueError("Invalid expression (too many numbers)")
    return stack[0]


def fmt(value):
    """Show 3.0 as 3, keep 2.5 as 2.5."""
    return f"{value:g}" if isinstance(value, float) else value


def preorder(root):
    if root is None:
        return []
    return [fmt(root.value)] + preorder(root.left) + preorder(root.right)


def inorder(root):
    
    if root is None:
        return []
    if root.value in OPERATORS:
        return ["("] + inorder(root.left) + [root.value] + inorder(root.right) + [")"]
    return [fmt(root.value)]


def postorder(root):
    if root is None:
        return []
    return postorder(root.left) + postorder(root.right) + [fmt(root.value)]


def evaluate(root):
    """Evaluate the tree recursively."""
    if root.value not in OPERATORS:    # leaf = number
        return root.value

    a = evaluate(root.left)
    b = evaluate(root.right)

    if root.value == "+":
        return a + b
    if root.value == "-":
        return a - b
    if root.value == "*":
        return a * b
    if root.value == "/":
        if b == 0:
            raise ZeroDivisionError("Division by zero")
        return a / b


def main():
    print("=== Expression Tree Calculator ===")
    print("Enter a POSTFIX expression (separate with spaces).")
    print("Example: 3 4 + 2 *\n")

    expression = input("Expression: ")

    try:
        root = build_tree(expression)
        result = evaluate(root)
    except (ValueError, ZeroDivisionError) as error:
        print("Error:", error)
        return

    print("\nPreorder  (Prefix) :", " ".join(map(str, preorder(root))))
    print("Inorder   (Infix)  :", " ".join(map(str, inorder(root))))
    print("Postorder (Postfix):", " ".join(map(str, postorder(root))))
    print("\nResult =", f"{result:g}")


if __name__ == "__main__":
    main()
