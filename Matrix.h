// Matrix.h
#ifndef MATRIX_H
#define MATRIX_H
#include <iostream>


//******** Don't touch the next lines! ********
//you may use the struct for your convenience, you don't really have to.
typedef struct matrix_dims {
    int rows, cols;
}matrix_dims;
//******** From now-on you can write your code ********

class Matrix {
    private:
    int rows, cols;
    float* data;

    // --- מתודות עזר פרטיות לדירוג מטריצה ---

    // מחליפה בין שתי שורות במטריצה
    void swap_rows(int row1, int row2);

    // מכפילה את כל איברי השורה הנתונה בסקלר
    void multiply_row(int row, float scalar);

    // מוסיפה לשורת היעד (target_row) את שורת המקור (source_row) כשהיא מוכפלת בסקלר
    void add_row_multiple(int target_row, int source_row, float scalar);

    public:

    // Constructs Matrix of size rows × cols. And inits all elements to 0.
    Matrix (int rows, int cols);

    // Construct a matrix of size 1 × 1. Initialize the single element to 0.
    Matrix();

    // Constructs a matrix from another Matrix “other”.
    Matrix (const Matrix& other);

    // Release all resources owned by the class.
    ~Matrix ();

    // Assigns “other” to “this”.
    Matrix& operator= (Matrix const& other);

    // Calculates the elementwise addition of each element in “this” and “other” and assigns it to “this”.
    // for example:A+=B //now: (A)ij = (A)ij + (B)ij
    Matrix& operator+= (Matrix const& other);

    // Calculates the elementwise addition of each element in “this” and “other” and returns
    // a new Matrix that is the product of the calculation.
    Matrix operator+ (Matrix const& other) const;

    // Calculates Matrix Multiplication as learned in “Linear Algebra 1” and returns
    // a new Matrix that is the product of the calculation
    Matrix operator*(Matrix const& other)const;

    // Calcs the element-wise multiplication of each element of “this” with “scalar” and returns
    // a new Matrix that is the product of the calc.
    // for example: A ⋅ scalar will return a new Matrix, B, where:
    // (B)ij = (A)ij ⋅ scalar
    Matrix operator*(float scalar) const;

    //A(i,j) will return the element in cell (i,j) of Matrix A.
    float operator() (int i, int j) const;
    float& operator()(int i, int j) ;


    //Let A be a matrix with i rows and j columns.
    // Then A has i*j cells.
    // For every 0 <= k < i*j: A[k] will return the k'th element as if A is represented as a vector.
    float operator[] (int k) const;
    float& operator[](int k);

    int get_rows() const { return rows; }
    int get_cols() const { return cols; }

    void plain_print () const;

    Matrix& transpose();

    Matrix& vectorize();

    //Returns a new Matrix which is the elementwise multiplicatio of “this” Matrix with “other” Matrix.
    Matrix dot(const Matrix&  other) const;

    //Returns the Frobenius norm of the given matrix that calcs as:A.norm()= sqrt(∑i,j (Aij)**2)
    float norm()const;

    //Returns the index of the largest number in the matrix. In the case of a tie, return the lower index.
    int argmax() const;

    //Returns the sum of all elements in the Matrix.
    float sum() const;

    // מוצאת את אינדקס השורה עם הערך המוחלט המקסימלי בעמודה נתונה, החל משורה מסוימת
    int get_pivot_row(int col, int start_row) const;

    //Returns a new Matrix in reduced row echelon form  of the original.
    Matrix rref() const;


};

Matrix operator*(float scalar, const Matrix& matrix);

std::ostream& operator<<(std::ostream& os, const Matrix& m);

std::istream& operator>>(std::istream& is, Matrix& m);



#endif //MATRIX_H