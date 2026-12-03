#include "sdk/ai/math.h"


namespace sdk::ai
{


double sigmoid(double x) { 
  if (x < 0) return std::exp(x) / (1.0 + std::exp(x));
  return 1.0 / (1.0 + std::exp(-x)); 
}

/// f'(x) = f(x) * (1 - f(x)), f : sigmoid
double d_sigmoid(double x) { return sigmoid(x) * (1.0 - sigmoid(x)); }


/// tanh(x) = 2f(2x) - 1, f : sigmoid
double tanh(double x) { return std::tanh(x); }

/// tanh'(x) = 1 - tanh(x)^2
double d_tanh(double x) { return 1.0 - tanh(x) * tanh(x); }


double relu(double x) { return x > 0.0 ? x : 0.0; }

double d_relu(double x) { return x > 0.0 ? 1.0 : 0.0; }


std::vector<double> softmax(const std::vector<double>& xs) {
  std::vector<double> res(xs.size());
  double s = 0.0, m = *std::max_element(xs.begin(), xs.end());
  for (size_t i = 0; i < xs.size(); ++i) {
    res[i] = std::exp(xs[i] - m);
    s += res[i];
  }
  for (size_t i = 0; i < res.size(); ++i) { res[i] /= s; }
  return res;
}


} // namespace sdk::ai