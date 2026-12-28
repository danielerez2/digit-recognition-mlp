#include "Activation.h"

#include <cmath>

Matrix activation::relu(const Matrix& input_matrix) {
    Matrix output_matrix(input_matrix);

    for (int i = 0; i < input_matrix.get_cols() * input_matrix.get_rows(); ++i) {
        if (output_matrix[i] <= 0) {
            output_matrix[i] = 0.0f;
        }
    }

    return output_matrix;
}

Matrix activation::softmax(const Matrix& input_matrix) {
    Matrix result (input_matrix);
    float sum = 0;
    for (int i = 0; i < input_matrix.get_cols() * input_matrix.get_rows(); ++i) {
        result[i] = std::exp(input_matrix[i]);
        sum += result[i];
    }
    float inv_sum = 1.0f / sum;
    for (int i = 0 ; i < input_matrix.get_rows() * input_matrix.get_cols(); ++i) {
        result[i] = result[i] * inv_sum;
    }
    return result;
}
