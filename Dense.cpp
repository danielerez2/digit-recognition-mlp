#include "Dense.h"

//Constructs a Layer with its fields.
Dense::Dense(const Matrix& weights, const Matrix& biases, ActFunc act_func) :
            weights(weights), biases(biases), act_func(act_func){}

//Constructs a Layer with weights and biases as the default constructor of class Matrix,
//and activation as a nullptr.
Dense::Dense(): act_func(nullptr){}

//Applies the layer to the input Matrix and returns a new Matrix.
Matrix Dense::operator()(const Matrix& m) const{
    return act_func(weights * m + biases);
}

