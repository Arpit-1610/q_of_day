# Student Performance Analysis

Loads `student_performance.csv`, validates it, drops rows with a missing target, splits into train/validation sets, imputes with train medians, and visualizes correlations with `final_marks`.

**Note:** The file is a single script with no functions, so complexity is given per step.
**Notation:** `n` = rows, `d` = columns (5 here).

## Requirements

`pandas`, `seaborn`, `matplotlib`, `scikit-learn`

## Input

CSV file `student_performance.csv` with columns:

| Column | Valid range |
|---|---|
| `study_hours` | 0–24 |
| `attendance` | 0–100 |
| `sleep_hours` | 0–24 |
| `previous_scores` | 0–100 |
| `final_marks` (target) | 0–100 |

## Steps

| # | Step | Description | Time | Space |
|---|---|---|---|---|
| 1 | `pd.read_csv` | Load CSV | O(n·d) | O(n·d) |
| 2 | Validation checks | Empty check, column presence, all-NaN columns, range checks (raises `ValueError`) | O(n·d) | O(n) (boolean masks) |
| 3 | `dropna(subset=["final_marks"])` | Drop rows with a missing target | O(n) | O(n·d) (copy) |
| 4 | `X`, `y` selection | Features = first 4 cols, target = `final_marks` | O(n·d) | O(n·d) |
| 5 | `train_test_split` | 80/20 split, `random_state=42` | O(n·d) | O(n·d) |
| 6 | `median` + `fillna` | Fill NaNs in `X_train`, `X_valid` and `df` with train medians | O(n·d) | O(d) extra |
| 7 | `df.corr` | Pearson correlation matrix; prints correlation with `final_marks` | O(n·d²) | O(d²) |
| 8 | `sns.heatmap` | Correlation heatmap | O(d²) | O(d²) |
| 9 | `sns.pairplot` | d×d grid of scatter/hist plots | O(n·d²) | O(n·d²) |
| 10 | `sns.scatterplot` | `study_hours` vs `final_marks` | O(n) | O(n) |

**Overall:** Time O(n·d²), Space O(n·d).

## Error Handling

| Exception | Message |
|---|---|
| `FileNotFoundError` | File not found |
| `pd.errors.EmptyDataError` | File is empty |
| `pd.errors.ParserError` | Cannot parse file |
| `ValueError` | Validation failure |
| `Exception` | Any unexpected error |

## Output

- Console: dataset shape, null counts (raw, then after imputation), correlation with `final_marks`, train/validation shapes
- Plots: correlation heatmap, pairplot, study hours vs final marks scatter plot
