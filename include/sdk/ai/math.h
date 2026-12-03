#ifndef SDK_AI_MATH_H
#define SDK_AI_MATH_H

#include <cmath>
#include <vector>

#include "sdk/ai/tensor.h"


namespace sdk::ai
{


double sigmoid(double x);

/// f'(x) = f(x) * (1 - f(x)), f : sigmoid
double d_sigmoid(double x);


/// tanh(x) = 2f(2x) - 1, f : sigmoid
double tanh(double x);

/// tanh'(x) = 1 - tanh(x)^2
double d_tanh(double x);


double relu(double x);

double d_relu(double x);


std::vector<double> softmax(const std::vector<double>& xs);


} // namespace sdk::ai


#endif // #ifndef SDK_AI_MATH_H