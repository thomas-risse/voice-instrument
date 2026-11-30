#ifndef UTILITY_H
#define UTILITY_H

#include <math.h>

template <typename Tin, typename Tout>
Tout linearMap(Tin valIn, Tin minIn, Tin maxIn,
               Tout minOut, Tout maxOut, Tout alpha = Tout(1))
{
  // float valOut = 1.01 / (1.0 + pow(2, 5.0 - 10.0 * ((Tout)valIn - (Tout)minIn) / ((Tout)maxIn - (Tout)minIn)))
  //   * (maxOut - minOut)
  //   + minOut;
  float valOut = pow(((Tout)valIn - (Tout)minIn) / ((Tout)maxIn - (Tout)minIn), alpha) * (maxOut - minOut) + minOut;
  return valOut;
}

template <typename T>
T softClip(T valIn)
{
  return tanh(valIn) * 2 / M_PI;
}

#endif // UTILITY_H