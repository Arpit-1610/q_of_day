import pandas as pd
import seaborn as sns
import matplotlib.pyplot as plt
from sklearn.model_selection import train_test_split
data = "student_performance.csv"

try:
    df = pd.read_csv(data)
    cols = ["study_hours", "attendance", "sleep_hours", "previous_scores", "final_marks"]

    if df.empty:
        raise ValueError(f"The file '{data}' is empty but contains the header row.")
    if not all(col in df.columns for col in cols):
        raise ValueError(f"The file '{data}' does not contain all required columns.")
    if df[cols].isnull().all().any():
        raise ValueError(f"The file '{data}' contains only NaN values in one or more required columns.")
    if ((df["study_hours"] < 0) | (df["study_hours"] > 24)).any():
        raise ValueError("The 'study_hours' column contains values outside the range of 0 to 24.")
    if ((df["attendance"] < 0) | (df["attendance"] > 100)).any():
        raise ValueError("The 'attendance' column contains values outside the range of 0 to 100.")
    if ((df["sleep_hours"] < 0) | (df["sleep_hours"] > 24)).any():
        raise ValueError("The 'sleep_hours' column contains values outside the range of 0 to 24.")
    if ((df["previous_scores"] < 0) | (df["previous_scores"] > 100)).any():
        raise ValueError("The 'previous_scores' column contains values outside the range of 0 to 100.")
    if ((df["final_marks"] < 0) | (df["final_marks"] > 100)).any():
        raise ValueError("The 'final_marks' column contains values outside the range of 0 to 100.")

    df = df.dropna(subset=["final_marks"]).copy()
    print("Dataset shape: ", df.shape)
    print(df.isnull().sum())

    X = df[cols[:-1]] #Select all columns except the last one
    y = df[cols[-1]]  #Select the last column as target variable

    X_train, X_valid, y_train, y_valid = train_test_split(X, y, test_size=0.20, random_state=42)

    # Impute missing values with median for numeric columns
    median_values = X_train.median(numeric_only=True)
    X_train.fillna(median_values, inplace=True)
    X_valid.fillna(median_values, inplace=True)
    df.fillna(median_values, inplace=True)

    print(f"\nDataset after Imputation:\n{df.isnull().sum()}")

    correlation_matrix = df.corr(numeric_only=True)
    print(f"\nCorrelation with Final Marks:\n{correlation_matrix['final_marks'].sort_values(ascending=False)}")

    # Heatmap visualization of the correlation matrix
    plt.figure(figsize=(8, 6))
    sns.heatmap(correlation_matrix, annot=True, cmap="coolwarm", fmt=".3f")
    plt.title("Feature Correlation Heatmap")
    plt.tight_layout()
    plt.show()

    # Pairplot visualization of the dataset
    sns.pairplot(df)
    plt.show()

    # Scatter plot of study_hours vs final_marks
    plt.figure(figsize=(8, 6))
    sns.scatterplot(data=df, x="study_hours", y="final_marks")
    plt.title("Study Hours vs Final Marks")
    plt.xlabel("Study Hours")
    plt.ylabel("Final Marks")
    plt.tight_layout()
    plt.show()

    print(f"\nTraining Set Shape: X_train={X_train.shape}, y_train={y_train.shape}")
    print(f"Validation Set Shape: X_valid={X_valid.shape}, y_valid={y_valid.shape}")

except FileNotFoundError:
    print(f"Error: The file '{data}' was not found.")
except pd.errors.EmptyDataError:
    print(f"Error: The file '{data}' is empty.")
except pd.errors.ParserError:
    print(f"Error: The file '{data}' could not be parsed. Please check the file format.")
except ValueError as ve:
    print(f"ValueError: {ve}")
except Exception as e:
    print(f"An unexpected error occurred: {e}")
