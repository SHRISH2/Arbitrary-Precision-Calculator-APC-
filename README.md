Arbitrary Precision Calculator (APC)
A high-performance calculator written in C designed to perform arithmetic operations on integers of arbitrary length. Unlike standard integer types that are limited by bit-width (e.g., 64-bit), this tool can handle numbers with hundreds or thousands of digits.

🧠 Data Structure & Logic
The core of this project is a Doubly Linked List implementation. Each node stores a segment of the number, allowing for:

Infinite Precision: Limited only by the available system memory.

Efficient Traversal: Bidirectional nodes allow for easy implementation of borrow/carry logic during subtraction and addition.

Dynamic Scaling: The list grows and shrinks based on the size of the operands.

🚀 Supported Operations
Addition: Handles carries across nodes.

Subtraction: Implements borrow logic and handles negative results.

Multiplication: Uses iterative addition or efficient digit-by-digit multiplication algorithms.

Division: Implements long division logic for massive integers.

📂 Project Structure
main.c: Command-line interface and expression parsing.

apc.c: Core mathematical logic for all operations.

list.c / list.h: Doubly linked list implementation (insert, delete, traverse).

apc.h: Function prototypes and structure definitions.

💻 Compilation & Usage
Bash
gcc main.c apc.c list.c -o apc
./apc "12345678901234567890 + 98765432109876543210"