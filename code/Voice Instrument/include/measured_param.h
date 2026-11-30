#ifndef MEASURED_PARAM_H
#define MEASURED_PARAM_H

#include "utility.h"

class MeasuredParam
{
private:
  float val, min, max;

public:
  MeasuredParam(float init, float min = 0, float max = 1)
  {
    val = init;
    this->min = min;
    this->max = max;
  };
  ~MeasuredParam() {};

  void operator=(float value)
  {
    val = value;
    if (val < min)
    {
      min = val;
    }
    else if (val > max)
    {
      max = val;
    }
  };

  void setSmoothed(float value, float alpha)
  {
    val = alpha * value + (1.0 - alpha) * val;
    if ((val < min) and (!clipMin))
    {
      min = val;
    }
    else if ((val > max) and (!clipMax))
    {
      max = val;
    }
  }

  float Value() { return val; }
  float Min() { return min; };
  float Max() { return max; };

  float Scaled(float lowTarget, float HighTarget, float alpha = 1.0)
  {
    return linearMap(val, min, max, lowTarget, HighTarget, alpha);
  }

  bool clipMax{false}, clipMin{false};
};

#endif // MEASURED_PARAM_H