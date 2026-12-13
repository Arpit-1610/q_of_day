# Matrix.java

2D `double` matrix class with basic linear algebra operations.

**Fields:** `int rows`, `int cols`, `double[][] data`

**Notation:** a matrix is `r × c`. For square matrices, `n = rows = cols`. For `multiply`, A is `m × n` and B is `n × p`.

---

## Constructor

### `Matrix(double[][] data)`
Validates and wraps a 2D array (stored by reference, not copied).

- **Throws** `IllegalArgumentException` if the array is null/empty, has empty rows, or is jagged.
- **Time:** O(r) **Space:** O(1)

---

## Methods

| Method | Description | Returns | Time | Space |
|---|---|---|---|---|
| `toString()` | Tab-separated rows, one per line | `String` | O(r·c) | O(r·c) |
| `add(B)` | Element-wise sum. Prints error and returns `null` if dimensions differ | `Matrix` | O(r·c) | O(r·c) |
| `subtract(B)` | Element-wise difference (`this - B`). Same dimension check as `add` | `Matrix` | O(r·c) | O(r·c) |
| `scalar_multiply(num)` | Multiplies every element by `num` | `Matrix` | O(r·c) | O(r·c) |
| `multiply(B)` | Matrix product. Requires `cols == B.rows`, else prints error and returns `null` | `Matrix` (`m × p`) | O(m·n·p) | O(m·p) |
| `transpose()` | Swaps rows and columns | `Matrix` (`c × r`) | O(r·c) | O(r·c) |
| `minorMatrix(row, col)` | Matrix with the given row and column removed | `Matrix` (`(r-1) × (c-1)`) | O(r·c) | O(r·c) |
| `determinant()` | Closed-form for 1×1, 2×2, 3×3 only | `double` | O(1) | O(1) |
| `cofactorMatrix()` | Matrix of signed minor determinants `(-1)^(i+j) · det(minor)`. Square only, else `null` | `Matrix` | O(n⁴) | O(n²) |
| `adjoint()` | Transpose of the cofactor matrix. Square only, else `null` | `Matrix` | O(n⁴) | O(n²) |
| `inverse()` | `adjoint / determinant`. Returns `null` if not square or if determinant is 0 | `Matrix` | O(n⁴) | O(n²) |

**Notes on complexity**
- `cofactorMatrix`: n² minors, each built in O(n²) → O(n⁴). Determinant calls are O(1) since they are only implemented up to 3×3.
- `determinant`: constant because only fixed formulas for n ≤ 3 are implemented.
