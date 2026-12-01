/**
@file  quantopricers.cpp
@brief Closed-form quanto forward and quanto European option pricing.
       Extracted from qflib/pricers/simplepricers.cpp (our additions only).
*/

#include <qflib/pricers/simplepricers.hpp>
#include <qflib/math/stats/normaldistribution.hpp>
#include <cmath>

BEGIN_NAMESPACE(qf)

/** The quanto forward price of an asset */
double quantoFwdPrice(double spot, double timeToExp, double intRate, double divYield,
                      double assetVol, double fxVol, double correl)
{
  double fwd = fwdPrice(spot, timeToExp, intRate, divYield);
  QF_ASSERT(assetVol >= 0.0, "asset volatility must be non-negative");
  QF_ASSERT(fxVol >= 0.0, "FX volatility must be non-negative");
  QF_ASSERT(correl <= 1.0 && correl >= -1.0, "asset-FX correlation must be in [-1, 1]");

  double cvx = exp(correl * assetVol * fxVol * timeToExp);
  return cvx * fwd;
}

double quantoEuropeanOptionBS(int payoffType, double spot, double strike, double timeToExp,
                                double discRate, double growthRate,double divYield, double assetVol, 
                                double fxVol, double correl)
{
  QF_ASSERT(payoffType == 1 || payoffType == -1, "payoffType must be 1 or -1");
  QF_ASSERT(strike >= 0.0, "strike must be non-negative");
  QF_ASSERT(timeToExp >= 0.0, "timeToExp must be non-negative");
  QF_ASSERT(assetVol >= 0.0, "assetVol must be non-negative");
  QF_ASSERT(fxVol >= 0.0, "fxVol must be non-negative");
  QF_ASSERT(correl >= -1.0 && correl <= 1.0, "correl must lie in [-1, 1]");

  double phi = payoffType;
  double divYieldEff = discRate - growthRate + divYield - correl * assetVol * fxVol;

  double fwd  = spot * exp((discRate - divYieldEff) * timeToExp);
  double sigT = assetVol * sqrt(timeToExp);
  double d1 = log(fwd / strike) / sigT + 0.5 * sigT;
  double d2 = d1 - sigT;
  double df = exp(-discRate * timeToExp);
  NormalDistribution normal;
  double price = phi * df * (fwd * normal.cdf(phi * d1) - strike * normal.cdf(phi * d2));
  return price;
}

END_NAMESPACE(qf)
