#include "sdk/math/function.h"


namespace sdk::math
{
  

std::vector<double> softmax(const std::vector<double>& xs) {
  std::vector<double> out(xs.size());

  double max_val = *std::max_element(xs.begin(), xs.end());
  double sum = 0.0;
  for (size_t i = 0; i < xs.size(); ++i) {
    out[i] = std::exp(xs[i] - max_val);
    sum += out[i];
  }
  for (size_t i = 0; i < out.size(); ++i) { out[i] /= sum; }
  return out;
}


} // namespace sdk::math