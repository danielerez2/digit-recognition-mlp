#include "MlpNetwork.h"
#define FIRST_DENSE 0
#define SECOND_DENSE 1
#define THIRD_DENSE 2
#define FORTH_DENSE 3

MlpNetwork::MlpNetwork(const Matrix weights[], const Matrix biases[], const ActFunc acts[]) {
    for (int i = 0; i < MLP_SIZE; ++i) {
        layers[i] = Dense(weights[i], biases[i], acts[i]);
    }
}

// Applies the entire network to the vector input. Returns a digit struct type.
digit MlpNetwork::operator()(const Matrix& input) const {
    Matrix current_out = input;
    for (int i = 0; i < MLP_SIZE; ++i) {
        current_out = layers[i](current_out);
    }

    digit num;
    num.value = current_out.argmax();
    num.probability = current_out[num.value];

    return num;
}