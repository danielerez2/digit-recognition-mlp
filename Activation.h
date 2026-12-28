#ifndef ACTIVATION_H
#define ACTIVATION_H

#include "Matrix.h"

namespace activation {
    Matrix relu(const Matrix& input);
    Matrix softmax(const Matrix& input_matrix);
}


#endif //ACTIVATION_H