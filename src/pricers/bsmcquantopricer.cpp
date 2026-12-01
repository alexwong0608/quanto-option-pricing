#include <qflib/pricers/bsmcquantopricer.hpp>
#include <qflib/pricers/bsmcpricer.hpp>
#include <cmath>
using namespace std;

BEGIN_NAMESPACE(qf)
BsMcQuantoPricer::BsMcQuantoPricer(SPtrProduct prod,
                                     SPtrYieldCurve discountCurve,
                                     SPtrYieldCurve growthYieldCurve,
                                     double divYield,
                                     SPtrVolatilityTermStructure assetVol,
                                     SPtrVolatilityTermStructure fxVol,
                                     double correl,
                                     double spot,
                                     McParams mcparams)
: BsMcPricer(prod, discountCurve, divYield, assetVol, spot, mcparams)
{
    Vector const& fixtimes = prod->fixTimes();
    double t1 = 0.0;
    for (size_t i = 0; i < fixtimes.size(); ++i) {
        double t2 = fixtimes[i];
        double dt = t2 - t1;
        double fwdAssetVol = assetVol->fwdVol(t1, t2);
        double fwdFxVol = fxVol->fwdVol(t1, t2);
        double var = fwdAssetVol * fwdAssetVol * dt;
        setDrift(i, (growthYieldCurve->fwdRate(t1, t2) - divYield + correl * fwdAssetVol * fwdFxVol) * dt - 0.5 * var);
        t1 = t2;
    }
}


END_NAMESPACE(qf)