# `Matrix` Class Documentation

Header-only C++ matrix class (`float` storage, `1`-based element indexing via `operator()(i, j)`).

## Conventions & Notes

- **Dimensions:** `order` is `{rows, cols}` with `rows >= 1` and `cols >= 1`.
- **Indexing:** `operator()(i, j)` uses `1`-based indices (`1 <= i <= rows`, `1 <= j <= cols`) and throws `std::out_of_range` otherwise. Internal `data` is `0`-based `std::vector<std::vector<float>>`.
- **Errors:** Invalid dimensions, mismatched orders, out-of-range indices, and singular matrices throw `std::invalid_argument` or `std::out_of_range`.
- **Complexity variables:**
  - `r`, `c`: rows and columns of the matrix.
  - `(m x k)` and `(k x p)`: dimensions of left and right operands in matrix multiplication.
  - `n`: dimension of a square (`n x n`) matrix.
  - Space complexities below count newly allocated storage (`std::vector` buffers) and exclude input size unless noted.

---

## Complexity Summary

| Operation / Method | Time Complexity | Space Complexity | Notes |
| :--- | :--- | :--- | :--- |
| `Matrix(Order, inputs)` | $O(r \cdot c)$ | $O(r \cdot c)$ | Validates row lengths; moves `inputs` into `data`. |
| `operator+(other)` | $O(r \cdot c)$ | $O(r \cdot c)$ | Element-wise addition for identical `order`. |
| `operator*(float s)` | $O(r \cdot c)$ | $O(r \cdot c)$ | Scalar multiplication across all entries. |
| `operator*(other)` | $O(m \cdot k \cdot p)$ | $O(m \cdot p)$ | Skips rows/entries where `data[i][k] == 0.0f`. |
| `det()` | $O(n^3)$ | $O(n^2)$ | Partial-pivoting elimination on a `temp` copy ($O(1)$ time/space for `n <= 2`). |
| `transpose()` | $O(r \cdot c)$ | $O(r \cdot c)$ | Swaps `(i, j)` to `(j, i)` into a `c x r` matrix. |
| `adjoint()` (nonsingular) | $O(n^3)$ | $O(n^2)$ | Uses `det()` + `inverse()` when `fabs(det()) > 1e-7`. |
| `adjoint()` (near-singular/singular) | $O(n^5)$ | $O(n^2)$ | Fallback cofactor loop calling `det()` for each of $n^2$ entries. |
| `inverse()` | $O(n^3)$ | $O(n^2)$ | Gauss-Jordan elimination on an `n x 2n` augmented matrix. |
| `operator()(i, j)` | $O(1)$ | $O(1)$ | Bounds check and direct `1`-based lookup. |

---

## Method Details

### `Matrix(array<int, 2> Order, vector<vector<float>> inputs)`
- **Time:** $O(r \cdot c)$ to check `inputs.size()` and each row's column count.
- **Space:** $O(1)$ extra heap allocation beyond `inputs` (moved into `data`); $O(r \cdot c)$ total stored elements.

### `operator+(const Matrix &other) const`
- **Time:** $O(r \cdot c)$ over every cell `(i, j)`.
- **Space:** $O(r \cdot c)$ for the result buffer.

### `operator*(float s) const`
- **Time:** $O(r \cdot c)$ over every cell `(i, j)`.
- **Space:** $O(r \cdot c)$ for the result buffer.

### `operator*(const Matrix &other) const`
- **Time:** Worst-case $O(m \cdot k \cdot p)$ using `i-k-j` loop order. Zero values in `data[i][k]` skip the inner `j` loop.
- **Space:** $O(m \cdot p)$ for the output matrix.

### `det() const`
- **Time:** $O(1)$ for `n == 1` and `n == 2`; $O(n^3)$ for `n >= 3` due to nested column, row-swap/pivot, and row-elimination loops.
- **Space:** $O(1)$ for `n <= 2`; $O(n^2)$ for the `temp` copy of `data`.

### `transpose() const`
- **Time:** $O(r \cdot c)$ copying each element to `(j, i)`.
- **Space:** $O(r \cdot c)$ for the transposed matrix.

### `adjoint() const`
- **Time:**
  - $O(1)$ for `n == 1`.
  - $O(n^3)$ when `fabs(static_cast<double>(det())) > 1e-7`, dominated by `det()` and `inverse()`.
  - $O(n^5)$ when falling back to cofactor expansion (`n^2` entries, each constructing an `(n - 1) x (n - 1)` matrix and calling `det()` in $O(n^3)$).
- **Space:** $O(n^2)$ for the output matrix and working buffers (`aug` in `inverse()` or `sub` in cofactor fallback).

### `inverse() const`
- **Time:** $O(1)$ for `n == 1`; $O(n^3)$ for `n >= 2` via Gauss-Jordan elimination with partial pivoting across `n` pivot columns and `2n` augmented columns.
- **Space:** $O(n^2)$ for the `n x 2n` augmented matrix and `n x n` inverse matrix.

### `operator()(int i, int j) const`
- **Time:** $O(1)$.
- **Space:** $O(1)$.

### `print()(int i, int j) const`
- **Time:** $O(n^2)$.
- **Space:** $O(1)$.