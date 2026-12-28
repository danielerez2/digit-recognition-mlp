// Dense.h
#ifndef DENSE_H
#define DENSE_H

#include "Activation.h"
#include "Matrix.h"

typedef Matrix (*ActFunc)(const Matrix& input);

class Dense {
    Matrix weights;
    Matrix biases;
    ActFunc act_func;

    public:
    //Constructs a Layer with its fields.
    Dense(const Matrix& weights, const Matrix& biases, ActFunc act_func);

    //Constructs a Layer with weights and biases as the default constructor of class Matrix,
    //and activation as a nullptr.
    Dense();

    //Applies the layer to the input Matrix and returns a new Matrix.
    Matrix operator()(const Matrix& m) const;

    Matrix get_weights() const {return weights;}
    Matrix get_bias() const  {return biases;}
    ActFunc get_activation() const {return act_func;}
};

#endif //DENSE_H