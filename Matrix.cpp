#include "Matrix.h"
#include <stdexcept>
#include <cmath>
const float PRINT_THRESHOLD = 0.1f;
const float EPSILON = 0.0001f;

    // Constructs Matrix of size rows x cols. Inits all elements to 0.
    Matrix::Matrix(int rows, int cols) {
        if (rows <= 0 || cols <= 0) {
            throw std::length_error("Matrix dimensions must be positive.");
        }
        this->rows = rows;
        this->cols = cols;
        data = new float[rows * cols](); // The '()' at the end initializes the array to 0
    }

    // Construct a matrix of size 1 x 1. Initialize the single element to 0.
    Matrix::Matrix() : Matrix(1, 1) {}

    // Constructs a matrix from another Matrix "other".
    Matrix::Matrix(const Matrix& other) {
        this->rows = other.rows;
        this->cols = other.cols;
        data = new float[rows * cols];
        for (int i = 0; i < rows * cols; i++) {
            data[i] = other.data[i];
        }
    }

    Matrix::~Matrix() {
        delete[] data;
    }

    // Assigns “other” to “this”.
    Matrix& Matrix::operator= (Matrix const& other) {
        if (this != &other) {
            delete[] data;
            this->rows = other.rows;
            this->cols = other.cols;
            data = new float[rows * cols];
            for (int i = 0; i < rows * cols; i++) {
                data[i] = other.data[i];
            }
        }
        return *this;
    }

    // Calculates the elementwise addition of each element in “this” and “other” and assigns it to “this”.
    // for example:A+=B //now: (A)ij = (A)ij + (B)ij
    Matrix& Matrix::operator+= (Matrix const& other) {
        if (this->rows != other.rows || this->cols != other.cols) {
            throw std::length_error("Matrix dimensions must be the same.");
        }
        for (int i = 0; i < rows * cols; i++) {
            data[i] += other.data[i];
            }
        return *this;
    }

    // Calculates the elementwise addition of each element in “this” and “other” and returns
    // a new Matrix that is the product of the calculation.
    Matrix Matrix::operator+ (Matrix const& other) const {
        if (this->rows != other.rows || this->cols != other.cols) {
            throw std::length_error("Matrix dimensions must be the same.");
        }
        auto new_matrix = Matrix(rows, cols);
        for (int i = 0; i < rows * cols; i++) {
            new_matrix.data[i] = other.data[i] + data[i];
        }
        return new_matrix;
    }

    // Calculates Matrix Multiplication as learned in “Linear Algebra 1” and returns
    // a new Matrix that is the product of the calculation
    Matrix Matrix::operator*(const Matrix& other) const {
        if (this->cols != other.rows) {
            throw std::length_error("Matrix dimensions mismatch for multiplication.");
        }

        Matrix result(this->rows, other.cols);

        for (int i = 0; i < this->rows; ++i) {
            for (int j = 0; j < other.cols; ++j) {
                float sum = 0.0f;

                for (int k = 0; k < this->cols; ++k) {
                    int indexA = i * this->cols + k;
                    int indexB = k * other.cols + j;
                    sum += this->data[indexA] * other.data[indexB];
                }

                int indexResult = i * result.cols + j;
                result.data[indexResult] = sum;
            }
        }
        return result;
    }

    // Calcs the element-wise multiplication of each element of “this” with “scalar” and returns
    // a new Matrix that is the product of the calc.
    // for example: A ⋅ scalar will return a new Matrix, B, where:
    // (B)ij = (A)ij ⋅ scalar
    Matrix Matrix::operator*(float const scalar) const {
        auto new_matrix = Matrix(rows, cols);
        for (int i = 0; i < rows * cols; i++) {
            new_matrix.data[i] = data[i] * scalar;
        }
        return new_matrix;
    }

float Matrix::operator()(int i, int j) const {
        if (i < 0 || i >= this->rows || j < 0 || j >= this->cols) {
            throw std::out_of_range("Matrix index out of range.");
        }
        return data[i * cols + j];
    }

float& Matrix::operator()(int i, int j) {
        if (i < 0 || i >= this->rows || j < 0 || j >= this->cols) {
            throw std::out_of_range("Matrix index out of range.");
        }
        return data[i * cols + j];
    }

float Matrix::operator[](int k) const {
    if (k < 0 || k >= this->rows * this->cols) {
        throw std::out_of_range("Matrix index out of range.");
    }
    return data[k];
    }

float& Matrix::operator[](int k) {
    if (k < 0 || k >= this->rows * this->cols) {
        throw std::out_of_range("Matrix index out of range.");
    }
    return data[k];
    }

// Prints all matrix elements, no return value.
//Prints a space after each element (including the last element in the row).
//Prints a newline after each row (including the last row).
void Matrix::plain_print() const {
        using std::cout;
        using std::endl;

        for (int i = 0 ; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                cout << (*this)(i , j) << " ";
            }
            cout << endl;
        }
    }


Matrix operator*(float scalar, const Matrix& matrix) {
    return matrix * scalar;
}

std::ostream& operator<<(std::ostream& os, const Matrix& m) {
        for (int i = 0; i < m.get_rows(); ++i) {
            for (int j = 0; j < m.get_cols(); ++j) {
                // הדפסה לפי הפסאודו-קוד בהוראות
                if (m(i, j) > PRINT_THRESHOLD) {
                    os << "**";
                } else {
                    os << "  "; // רווח כפול
                }
            }
            os << std::endl;
        }
        return os;
    }


std::istream& operator>>(std::istream& is, Matrix& m) {
        int total_elements = m.get_rows() * m.get_cols();

        for (int i = 0; i < total_elements; ++i) {
            if (!is.read((char*)&m[i], sizeof(float))) {
                throw std::runtime_error("Error reading matrix data from file.");
            }
        }
        return is;
    }


// ***************** Mathematical methods *****************
//Transforms “this” matrix into its transpose matrix
Matrix& Matrix::transpose() {
    auto temp_matrix (*this);
    this->rows = temp_matrix.get_cols();
    this->cols = temp_matrix.get_rows();

    for (int i = 0; i < temp_matrix.get_rows(); ++i) {
        for (int j = 0; j < temp_matrix.get_cols(); ++j) {
            (*this)(j , i) = temp_matrix(i, j);
        }
    }
        return *this;
}

Matrix& Matrix::vectorize() {
        this->rows = this->rows * this->cols;
        this->cols = 1;
        return *this;
    }

//Returns a new Matrix which is the elementwise multiplication of “this” Matrix with “other” Matrix.
Matrix Matrix::dot(const Matrix&  other) const {
        if (this->rows != other.rows || this->cols != other.cols) {
            throw std::length_error("Matrix dimensions mismatch.");
        }
        Matrix result(this->rows, this->cols);
        for (int i = 0; i < this->rows * this-> cols; ++i) {
            result.data[i] = this->data[i] * other.data[i];
        }
        return result;
    }

//Returns the Frobenius norm of the given matrix that calcs as:A.norm()= sqrt(∑i,j (Aij)**2)
float Matrix::norm() const {
        float sum = 0;
        for (int i = 0; i < this->get_rows() * this->get_cols(); ++i) {
            sum += data[i] * data[i];
        }
        return std::sqrt(sum);
    }

//Returns the index of the largest number in the matrix. In the case of a tie, return the lower index.
int Matrix::argmax() const {
        int idx = 0;
        for (int i = 0; i < this->get_rows() * this->get_cols(); ++i) {
            if ((*this)[i]> (*this)[idx]) {
                idx = i;
                }
            }
        return idx;
    }

    //Returns the sum of all elements in the Matrix.
    float Matrix::sum() const {
        float sum = 0;
        for (int i = 0; i < this->get_rows() * this->get_cols(); ++i) {
            sum += data[i];
        }
        return sum;
    }

// מחליפה בין שתי שורות במטריצה
void Matrix::swap_rows(int row1, int row2) {
        if (row1 < 0 || row1 >= this->get_rows() || row2 < 0 || row2 >= this->get_rows()) {
            throw std::out_of_range("Matrix index out of range.");
        }
        for (int j = 0; j < this->get_cols(); ++j) {
            std::swap((*this)(row1 , j), (*this)(row2 , j));
        }
    }

// מכפילה את כל איברי השורה הנתונה בסקלר
void Matrix::multiply_row(int row, float scalar) {
        if (row < 0 || row >= this->get_rows()) {
            throw std::out_of_range("Matrix index out of range.");
        }
        for (int j = 0; j < this->get_cols(); ++j) {
            (*this)(row , j) *= scalar;
        }
    }

// מוסיפה לשורת היעד (target_row) את שורת המקור (source_row) כשהיא מוכפלת בסקלר
void Matrix::add_row_multiple(int target_row, int source_row, float scalar) {
        if (target_row < 0 || target_row >= this->get_rows() ||
            source_row < 0 || source_row >= this->get_rows()) {
            throw std::out_of_range("Matrix index out of range.");
        }
        for (int j = 0; j < this->get_cols(); ++j) {
            (*this)(target_row , j) += (*this)(source_row , j) * scalar;
        }
    }

int Matrix::get_pivot_row(int col, int start_row) const {
        if (col < 0 || col >= this->get_cols() || start_row < 0 || start_row >= this->get_rows()) {
            throw std::out_of_range("Matrix index out of range.");
        }

        int max_idx = start_row;
        // שומרים את הערך המוחלט של האיבר הראשון כנקודת יחוס
        float max_val = std::abs((*this)(start_row, col));

        // רצים מהשורה הבאה ועד סוף העמודה למטה
        for (int i = start_row + 1; i < this->get_rows(); ++i) {
            float current_val = std::abs((*this)(i, col));
            if (current_val > max_val) {
                max_val = current_val;
                max_idx = i;
            }
        }

        return max_idx;
    }

    //Returns a new Matrix in reduced row echelon form  of the original.
    Matrix Matrix::rref() const {
        Matrix result (*this);
        int row_idx = 0;
        int col_idx = 0;

        while (row_idx < this->get_rows() && col_idx < this->get_cols()) {
            int pivot_row_idx = result.get_pivot_row(col_idx, row_idx);
            if (std::abs(result(pivot_row_idx, col_idx)) < EPSILON) {
                col_idx++;
                continue;
            }
            // making the row with the pivot the row we are currently working on
            result.swap_rows(pivot_row_idx , row_idx);
            // making the pivot 1
            result.multiply_row(row_idx, 1.0f/result(row_idx , col_idx));
            // making all other entries in col_idx 0
            for (int i = 0; i < this->get_rows(); ++i) {
                if (i == row_idx) {
                    continue;
                }
                result.add_row_multiple(i , row_idx , -result(i , col_idx));
            }
            row_idx++;
            col_idx++;
        }
        return result;
    }


