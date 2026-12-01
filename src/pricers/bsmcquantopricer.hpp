#pragma once
#include <qflib/pricers/bsmcpricer.hpp>

BEGIN_NAMESPACE(qf)

class BsMcQuantoPricer : public BsMcPricer
{
public:
  BsMcQuantoPricer(SPtrProduct prod,
                   SPtrYieldCurve discYieldCurve,
                   SPtrYieldCurve growthYieldCurve,
                   double divYield,
                   SPtrVolatilityTermStructure assetVol,
                   SPtrVolatilityTermStructure fxVol,
                   double correl,
                   double spot,
                   McParams mcparams);
};

END_NAMESPACE(qf)