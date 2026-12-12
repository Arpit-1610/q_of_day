# Question of the Day — 12-12-2026

## Problem Statement: Custom Matrix Library

Design and implement an importable, object-oriented **Matrix Library** in your programming language of choice. Users should be able to import your library into another file/script, instantiate a `Matrix` object from a 2D array/list, and perform standard linear algebra operations directly on `Matrix` instances.

---

## Requirements

### 1. Importability & Object Design
- Your code must be structured as a reusable module/library (e.g., `matrix.py`, `Matrix.java`, `matrix.hpp`, `matrix.js`, etc.) that can be imported into a separate driver/test file.
- `Matrix` must be a class/struct/object initialized with a 2D collection of numbers (integers or floating-point values), storing its dimensions (`rows`, `cols`) and elements.
- Provide a clean string representation (`__str__`, `toString()`, `operator<<`, etc.) so printing a `Matrix` object displays it in a readable grid format.

### 2. Required Operations
Implement the following methods (and optionally operator overloading such as `+`, `-`, `*` where supported by your language):

1. **Addition (`add`)**: Adds two matrices of the same dimensions ($A + B$).
2. **Subtraction (`subtract`)**: Subtracts one matrix from another of the same dimensions ($A - B$).
3. **Scalar Multiplication (`scalar_multiply` / `scale`)**: Multiplies every element of the matrix by a scalar number $k$ ($k \cdot A$).
4. **Matrix Multiplication (`multiply`)**: Multiplies two compatible matrices where `A.cols == B.rows` ($A \times B$).
5. **Transpose (`transpose`)**: Returns a new `Matrix` with rows and columns swapped ($A^T$).
6. **Determinant (`determinant`)**: Computes and returns the scalar determinant of a square matrix ($\det(A)$).
7. **Adjoint / Adjugate (`adjoint`)**: Returns the transpose of the cofactor matrix of a square matrix ($\text{adj}(A)$).
8. **Inverse (`inverse`)**: Computes and returns the multiplicative inverse of a non-singular square matrix ($A^{-1} = \frac{1}{\det(A)} \text{adj}(A)$).

---

## Constraints & Edge Cases to Handle

- **Empty or Jagged Matrices**: Raise an appropriate error/exception if initialized with an empty grid or rows of unequal lengths.
- **Dimension Mismatches**: Raise an error if `add`/`subtract` is called on matrices of different dimensions, or if `multiply` is called when `A.cols != B.rows`.
- **Non-Square Matrices**: Raise an error if `determinant`, `adjoint`, or `inverse` is called on a non-square matrix (`rows != cols`).
- **Singular Matrices**: Raise an error (e.g., `ValueError` / `ArithmeticException`) when attempting to compute the `inverse` of a matrix whose determinant is `0` (or within floating-point epsilon $|\det(A)| < 10^{-9}$).
- **Immutability (Recommended)**: Operations like `add`, `transpose`, `inverse`, etc. should return a **new** `Matrix` instance rather than mutating the original matrix in place.
- **No External Math Libraries**: Do not use built-in matrix/linear algebra packages (such as `NumPy`, `Eigen`, `Apache Commons Math`, `mathjs`). Implement the algorithms from scratch.

---

## Sample Usage & Test Cases

Below is an example of how a user should be able to import and interact with your library (shown in Python-style pseudocode—adapt syntax idiomatically to your chosen language):

```python
from matrix import Matrix

A = Matrix([
    [1, 2],
    [3, 4]
])

B = Matrix([
    [5, 6],
    [7, 8]
])

# 1. Addition
print(A.add(B))
# Expected:
# [[6, 8],
#  [10, 12]]

# 2. Subtraction
print(A.subtract(B))
# Expected:
# [[-4, -4],
#  [-4, -4]]

# 3. Scalar Multiplication
print(A.scalar_multiply(3))
# Expected:
# [[3, 6],
#  [9, 12]]

# 4. Matrix Multiplication
print(A.multiply(B))
# Expected:
# [[19, 22],
#  [43, 50]]

# 5. Transpose
print(A.transpose())
# Expected:
# [[1, 3],
#  [2, 4]]

# 6. Determinant
print(A.determinant())
# Expected: -2

# 7. Adjoint
print(A.adjoint())
# Expected:
# [[4, -2],
#  [-3, 1]]

# 8. Inverse
print(A.inverse())
# Expected:
# [[-2.0,  1.0],
#  [ 1.5, -0.5]]
```

### Additional Test Case (3x3 Matrix)

```text
Input Matrix C:
[[6, 1, 1],
 [4, -2, 5],
 [2, 8, 7]]

Determinant(C): -306

Adjoint(C):
[[-54,   1,   7],
 [-18,  40, -26],
 [ 36, -46, -16]]

Inverse(C) (rounded to 4 decimal places):
[[ 0.1765, -0.0033, -0.0229],
 [ 0.0588, -0.1307,  0.0850],
 [-0.1176,  0.1503,  0.0523]]
```
