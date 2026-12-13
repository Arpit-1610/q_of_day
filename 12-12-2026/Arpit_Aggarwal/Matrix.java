public class Matrix {
    int rows;
    int cols;
    double[][] data;

    Matrix(double[][] data){

        if(data == null || data.length == 0){
            throw new IllegalArgumentException("Matrix cannot be empty!");
        }
        if(data[0].length == 0){
            throw new IllegalArgumentException("Matrix cannot have empty rows!");
        }
        for (int i = 0; i < data.length ; i++){
            if(data[i] == null || data[i].length != data[0].length){
                throw new IllegalArgumentException("Matrix cannot be jagged!");
            }
        }
        this.rows = data.length;
        this.cols = data[0].length;
        this.data = data;
    }

    @Override
    public String toString(){
        StringBuilder result = new StringBuilder();
        for (int i = 0; i < rows;i++){
            for (int j = 0; j < cols;j++){
                result.append(data[i][j]).append("\t");
            }
            result.append("\n");
        }
        return result.toString();
    }

    public Matrix add(Matrix B){
        if(rows != B.rows || cols != B.cols){
            System.out.println("The dimension of the two matrix are not equal!");
            return null;
        }
        double[][] add = new double[rows][cols];
        for (int i = 0; i < rows; i++){
            for (int j = 0; j < cols; j++){
                add[i][j] = this.data[i][j] + B.data[i][j];
            }
        }
        return new Matrix(add);
    }

    public Matrix subtract(Matrix B){
        if(rows != B.rows || cols != B.cols){
            System.out.println("The dimension of the two matrix are not equal!");
            return null;
        }
        double[][] sub = new double[rows][cols];
        for (int i = 0; i < rows; i++){
            for (int j = 0; j < cols; j++){
                sub[i][j] = this.data[i][j] - B.data[i][j];
            }
        }
        return new Matrix(sub);
    }

    public Matrix scalar_multiply(double num){
        double[][] multi = new double[rows][cols];
        for (int i = 0; i < rows; i++){
            for (int j = 0; j < cols; j++){
                multi[i][j] = this.data[i][j]*num;
            }
        }
        return new Matrix(multi);
    }

    public Matrix multiply(Matrix B){
        if(cols != B.rows){
            System.out.println("The no. of cols of first matrix is not equal to the no. of rows of second matrix!");
            return null;
        }
        double[][] multiply = new double[rows][B.cols];
        for (int i = 0; i < rows; i++){
            for (int j = 0; j < B.cols; j++){
                for (int k = 0; k < cols; k++) {
                    multiply[i][j] += this.data[i][k] * B.data[k][j];
                }
            }
        }
        return new Matrix(multiply);
    }

    public Matrix transpose(){
        double[][] transpose = new double[cols][rows];
        for (int i = 0; i < rows; i++){
            for (int j = 0; j < cols; j++){
                transpose[j][i] = this.data[i][j];
            }
        }
        return new Matrix(transpose);
    }

    public Matrix minorMatrix(int row, int col) {
        double[][] minor = new double[rows - 1][cols - 1];
        int r = 0;
        for (int i = 0 ; i < rows ; i++){
            int c = 0;
            if(i == row) continue;
            for (int j = 0 ; j < cols ; j++){
                if(j == col) continue;
                minor[r][c] = this.data[i][j];
                c++;
            }
            r++;
        }
        return new Matrix(minor);
    }

    public double determinant(){
        if(rows != cols) {
            System.out.println("Enter a square matrix!");
            return 1;
        }
        double result = 0;
        if(rows == 1){
            result = this.data[0][0];
        } else if(rows == 2) {
            result = this.data[0][0]*this.data[1][1] - this.data[0][1]*this.data[1][0];
        } else if (rows == 3) {
            result = data[0][0] * (data[1][1] * data[2][2] - data[1][2] * data[2][1])
                    - data[0][1] * (data[1][0] * data[2][2] - data[1][2] * data[2][0])
                    + data[0][2] * (data[1][0] * data[2][1] - data[1][1] * data[2][0]);
        }
        else System.out.println("Work in progress");
        return result;
    }

    public Matrix cofactorMatrix(){
        if(rows != cols) {
            System.out.println("Enter a square matrix!");
            return null;
        }
        double[][] result = new double[rows][cols];

        for (int i = 0; i < rows; i++){
            for (int j = 0; j < cols; j++){
                Matrix minor = this.minorMatrix(i,j);
                double det = minor.determinant();
                result[i][j] = Math.pow(-1,i+j) * det;
            }
        }
        return new Matrix(result);
    }

    public Matrix adjoint(){
        if(rows != cols) {
            System.out.println("Enter a square matrix!");
            return null;
        }
        return this.cofactorMatrix().transpose();
    }

    public Matrix inverse(){
        if(rows != cols) {
            System.out.println("Enter a square matrix!");
            return null;
        }
        double det = this.determinant();
        if(det == 0){
            System.out.println("Inverse not possible as the determinant is zero");
            return null;
        }
        Matrix adj = this.adjoint();

        return adj.scalar_multiply(1.0/det);
    }
}
