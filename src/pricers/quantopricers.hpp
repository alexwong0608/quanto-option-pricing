/**
@file  quantopricers.hpp
@brief Closed-form quanto pricing functions (declared in qflib/pricers/simplepricers.hpp).
*/

#pragma once
#include <qflib/defines.hpp>

BEGIN_NAMESPACE(qf)

/** The quanto forward price of an asset */
double quantoFwdPrice(double spot, double timeToExp, double intRate, double divYield,
                      double assetVol, double fxVol, double correl);

/** Price of a European quanto call/put in the Black-Scholes model */
double quantoEuropeanOptionBS(int payoffType, double spot, double strike, double timeToExp,
                              double discRate, double growthRate, double divYield,
                              double assetVol, double fxVol, double correl);

END_NAMESPACE(qf)
