#include <qflib/pricers/multiassetbsmcquantopricer.hpp>
#include <cmath>
using namespace std;
BEGIN_NAMESPACE(qf)
MultiAssetBsMcQuantoPricer::MultiAssetBsMcQuantoPricer(SPtrProduct prod,
                                                     SPtrYieldCurve discYieldCurve,
                                                     std::vector<SPtrYieldCurve> const& growthYieldCurves,
                                                     Vector const& divYields,
                                                     Vector const& assetVols,
                                                     Vector const& fxVols,
                                                     Vector const& fxAssetCorrels,
                                                     Matrix const& correlMat,
                                                     Vector const& spots,
                                                     McParams mcparams)
: MultiAssetBsMcPricer(prod, discYieldCurve, divYields, assetVols, spots, correlMat, mcparams)
{
    Vector const& fixtimes = prod->fixTimes();
    size_t numAssets = assetVols.size();
    double t1 = 0.0;
    for (size_t i = 0; i < fixtimes.size(); ++i) {
        double t2 = fixtimes[i];
        double dt = t2 - t1;
        for (size_t j = 0; j < numAssets; ++j) {
            double sigmaS = assetVols[j];
            double sigmaQ = fxVols[j];
            double var = sigmaS * sigmaS * dt;
            setDrift(i, j, (growthYieldCurves[j]->fwdRate(t1, t2) - divYields[j] + fxAssetCorrels[j] * sigmaS * sigmaQ) * dt - 0.5 * var);
        }
        t1 = t2;
    }
}
END_NAMESPACE(qf)