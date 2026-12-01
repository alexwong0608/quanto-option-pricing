/**
@file  multiassetbsmcquantopricer.hpp
@brief Multi-asset quanto Monte Carlo pricer in the Black-Scholes model.
       Each asset may be denominated in its own foreign currency, with its own
       growth curve, FX volatility, and asset-FX correlation.
*/

#pragma once
#include <qflib/pricers/multiassetbsmcpricer.hpp>
#include <vector>

BEGIN_NAMESPACE(qf)

class MultiAssetBsMcQuantoPricer : public MultiAssetBsMcPricer
{
public:
  MultiAssetBsMcQuantoPricer(SPtrProduct prod,
                             SPtrYieldCurve discYieldCurve,
                             std::vector<SPtrYieldCurve> const& growthYieldCurves,
                             Vector const& divYields,
                             Vector const& assetVols,
                             Vector const& fxVols,
                             Vector const& fxAssetCorrels,
                             Matrix const& correlMat,
                             Vector const& spots,
                             McParams mcparams);
};

END_NAMESPACE(qf)
