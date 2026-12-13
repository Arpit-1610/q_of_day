# Question of the Day — 13-12-2026

## Problem Statement: Student Final Marks Prediction

Build an end-to-end data preprocessing and exploratory analysis pipeline (with an optional baseline regression model) to predict a student's **final marks** based on key academic and lifestyle indicators: `study_hours`, `attendance`, `sleep_hours`, and `previous_scores`. Your pipeline should clean raw tabular data, uncover underlying statistical relationships, and prepare reliable training and testing splits for predictive modeling.

---

## Requirements

### 1. Data Loading & Basic Exploratory Data Analysis (EDA)
- Load the student performance dataset into a structured tabular format (e.g., `pandas.DataFrame`).
- Inspect the dataset structure, including shape (`rows`, `cols`), column data types, and summary statistics (`mean`, `median`, `std`, `min`, `max`, and quartiles).
- Identify potential anomalies, out-of-range entries, or skewed distributions across all feature columns (`study_hours`, `attendance`, `sleep_hours`, `previous_scores`) and the target variable (`final_marks`).

### 2. Missing Value Handling
- Detect and quantify missing (`NaN` / `null`) values across each column.
- Apply an appropriate imputation or removal strategy justified by the feature distributions (e.g., mean/median imputation for numerical features, or dropping rows if missingness exceeds a critical threshold).
- Verify post-cleaning data integrity to ensure zero missing values remain before downstream analysis.

### 3. Feature Correlation & Visualization
- Compute the pairwise correlation matrix (e.g., Pearson correlation coefficient $r$) between all input features and `final_marks`.
- Generate clear, labeled visualizations—such as a **correlation heatmap** and **scatter/pair plots**—to illustrate how `study_hours`, `attendance`, `sleep_hours`, and `previous_scores` individually and jointly relate to `final_marks`.

### 4. Train-Test Data Splitting
- Separate the cleaned dataset into feature matrix $X$ (`study_hours`, `attendance`, `sleep_hours`, `previous_scores`) and target vector $y$ (`final_marks`).
- Split the data into **80% training** and **20% testing** subsets using a fixed random seed (`random_state=42`) to ensure reproducibility.
- Verify the shapes of `X_train`, `X_test`, `y_train`, and `y_test` after splitting.

---

## Constraints & Edge Cases to Handle

- **Empty or Corrupted Dataset**: Handle missing file paths or empty input tables gracefully with informative error messages.
- **Out-of-Bounds / Invalid Values**: Check for logical impossibilities (e.g., negative `study_hours`, `attendance > 100%`, `sleep_hours > 24`, or `final_marks` outside `[0, 100]`) before computing correlations.
- **Data Leakage Prevention**: Perform the 80/20 train-test split *before* fitting any learned imputers or feature scalers if extending the pipeline to model training, ensuring test statistics do not leak into training transformations.
- **Reproducibility**: Always specify a deterministic `random_state` when splitting data so results can be consistently verified.

---

## Sample Usage & Expected Workflow

Below is an example structure of how your script/notebook pipeline should execute and output key checkpoints (shown in Python):

```python
import pandas as pd
import seaborn as sns
import matplotlib.pyplot as plt
from sklearn.model_selection import train_test_split

# 1. Load Dataset & Basic EDA
df = pd.read_csv("student_performance.csv")
print("Dataset Shape:", df.shape)
print("\nSummary Statistics:\n", df.describe())

# 2. Handle Missing Values
print("\nMissing Values Before:\n", df.isnull().sum())
df.fillna(df.median(numeric_only=True), inplace=True)
print("\nMissing Values After:\n", df.isnull().sum())

# 3. Visualize Feature Correlations
corr_matrix = df.corr(numeric_only=True)
print("\nCorrelation with Final Marks:\n", corr_matrix["final_marks"].sort_values(ascending=False))

plt.figure(figsize=(8, 6))
sns.heatmap(corr_matrix, annot=True, cmap="coolwarm", fmt=".2f")
plt.title("Feature Correlation Heatmap")
plt.tight_layout()
plt.show()

# 4. Split Data (80% Train / 20% Test)
X = df[["study_hours", "attendance", "sleep_hours", "previous_scores"]]
y = df["final_marks"]

X_train, X_test, y_train, y_test = train_test_split(
    X, y, test_size=0.20, random_state=42
)

print(f"\nTraining Set Shape: X={X_train.shape}, y={y_train.shape}")
print(f"Testing Set Shape:  X={X_test.shape}, y={y_test.shape}")
```

### Sample Expected Console Output

```text
Dataset Shape: (1000, 5)

Missing Values Before:
study_hours        15
attendance         10
sleep_hours         8
previous_scores    12
final_marks         0
dtype: int64

Missing Values After:
study_hours        0
attendance         0
sleep_hours        0
previous_scores    0
final_marks        0
dtype: int64

Correlation with Final Marks:
final_marks        1.000000
previous_scores    0.842150
study_hours        0.764320
attendance         0.618940
sleep_hours        0.214510
Name: final_marks, dtype: float64

Training Set Shape: X=(800, 4), y=(800,)
Testing Set Shape:  X=(200, 4), y=(200,)
```