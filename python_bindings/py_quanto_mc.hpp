// Python bindings (CPython C API) for the quanto pricers.
// Extracted from qflib/pyqflib — our additions only; requires the qflib course library to build.

static 
PyObject*  pyQfQuantoBSMC(PyObject* pyDummy, PyObject* pyArgs)
{
PY_BEGIN;

    PyObject* pyPayoffType(NULL);
    PyObject* pySpot(NULL);
    PyObject* pyStrike(NULL);
    PyObject* pyTimeToExp(NULL);
    PyObject* pyDiscountCrv(NULL);
    PyObject* pyDivYield(NULL);
    PyObject* pyVolatility(NULL);
    PyObject* pygrowthcrv(NULL);
    PyObject* pyCorrel(NULL);
    PyObject* pyfxvol(NULL);
    PyObject* pyMcParams(NULL);
    PyObject* pyNPaths(NULL);

    if (!PyArg_ParseTuple(pyArgs, "OOOOOOOOOOOO", &pyPayoffType, &pyStrike, &pyTimeToExp, 
        &pySpot, &pyDiscountCrv, &pyDivYield, &pyVolatility, &pygrowthcrv, &pyfxvol, &pyCorrel,
        &pyMcParams, &pyNPaths))
        return NULL;

    int payoffType = asInt(pyPayoffType);
    double spot = asDouble(pySpot);
    double strike = asDouble(pyStrike);
    double timeToExp = asDouble(pyTimeToExp);

    std::string name = asString(pyDiscountCrv);
    qf::SPtrYieldCurve spyc = qf::market().yieldCurves().get(name);
    QF_ASSERT(spyc, "error: yield curve " + name + " not found");

    double divYield = asDouble(pyDivYield);
    // read volatility, either number or term structure
    qf::SPtrVolatilityTermStructure spvol;
    if (isString(pyVolatility)) { // check if input is an object name
        std::string volname = asString(pyVolatility);
        spvol = qf::market().volatilities().get(volname);
    }
    else { // assume real number
        double vol = asDouble(pyVolatility);
        spvol.reset(new qf::VolatilityTermStructure(&timeToExp, &timeToExp + 1,
            &vol, &vol + 1));
    }
    // read growth curve
    std::string growthname = asString(pygrowthcrv);
    qf::SPtrYieldCurve spgrowth = qf::market().yieldCurves().get(growthname);
    QF_ASSERT(spgrowth, "error: growth curve " + growthname + " not found");
   
    // read correlation
    double correl = asDouble(pyCorrel);
    // read fx volatility
    qf::SPtrVolatilityTermStructure fxvol;
    if (isString(pyfxvol)) {
        std::string fxvolname = asString(pyfxvol);
        fxvol = qf::market().volatilities().get(fxvolname);
        QF_ASSERT(fxvol, "error: fx volatility " + fxvolname + " not found");
    }
    else {
        double fxvolval = asDouble(pyfxvol);
        fxvol.reset(new qf::VolatilityTermStructure(&timeToExp, &timeToExp + 1,
            &fxvolval, &fxvolval + 1));
    }

    // read the MC parameters
    qf::McParams mcparams = asMcParams(pyMcParams);
    // read the number of paths
    unsigned long npaths = asInt(pyNPaths);

    // create the product
    qf::SPtrProduct spprod(new qf::EuropeanCallPut(payoffType, strike, timeToExp));
    // create the pricer
    qf::BsMcQuantoPricer bsmcpricer(spprod, spyc, spgrowth, divYield, spvol, fxvol, correl, spot, mcparams);
    // create the statistics calculator
    qf::MeanVarCalculator<double *> sc(bsmcpricer.nVariables());
    // run the simulation
    bsmcpricer.simulate(sc, npaths);
    // collect results
    qf::Matrix const& results = sc.results();
    // read out results
    size_t nsamples = sc.nSamples();
    double mean = results(0, 0);
    double stderror = results(1, 0);
    stderror = std::sqrt(stderror / nsamples);

    // write mean and standard error into a Python dictionary
    PyObject* ret = PyDict_New();
    int ok = PyDict_SetItem(ret, asPyScalar("Mean"), asPyScalar(mean));
    PyDict_SetItem(ret, asPyScalar("StdErr"), asPyScalar(stderror));
    return ret;
    
PY_END;
}

static
PyObject*  pyQfWorstOfQDigiBSMC(PyObject* pyDummy, PyObject* pyArgs)
{
PY_BEGIN;
  PyObject* pyPayoffType(NULL);
  PyObject* pyStrike(NULL);
  PyObject* pyTimeToFix(NULL);  
  PyObject* pyTimeToExp(NULL);
  PyObject* pySpots(NULL);
  PyObject* pyDiscountCrv(NULL);
  PyObject* pyGrowthCrvs(NULL);
  PyObject* pyDivYields(NULL);
  PyObject* pyVolatilities(NULL);
  PyObject* pyFxVols(NULL);
  PyObject* pyCorrels(NULL);
  PyObject* pyCorrelMatrix(NULL);
  PyObject* pyMcParams(NULL);
  PyObject* pyNPaths(NULL);


  if (!PyArg_ParseTuple(pyArgs, "OOOOOOOOOOOOOO",
        &pyPayoffType, &pyStrike, &pyTimeToFix, &pyTimeToExp, &pySpots,
        &pyDiscountCrv, &pyGrowthCrvs,
        &pyDivYields, &pyVolatilities,
        &pyFxVols, &pyCorrels,
        &pyCorrelMatrix, &pyMcParams, &pyNPaths))
    return NULL;

  int    payoffType = asInt(pyPayoffType);
  double strike     = asDouble(pyStrike);
  double timeToFix  = asDouble(pyTimeToFix);
  double timeToExp  = asDouble(pyTimeToExp);
  qf::Vector spots  = asVector(pySpots);
  size_t nassets    = spots.size();

  std::string dname = asString(pyDiscountCrv);
  qf::SPtrYieldCurve spdyc = qf::market().yieldCurves().get(dname);
  QF_ASSERT(spdyc, "error: discount yield curve " + dname + " not found");

  // parse list of growth-curve names, one per asset
  QF_ASSERT(PyList_Check(pyGrowthCrvs),
            "error: growthcrvs must be a Python list");
  QF_ASSERT(static_cast<size_t>(PyList_Size(pyGrowthCrvs)) == nassets,
            "error: need one growth curve per asset");
  std::vector<qf::SPtrYieldCurve> spgycs(nassets);
  for (size_t j = 0; j < nassets; ++j) {
    PyObject* pyName = PyList_GetItem(pyGrowthCrvs, j);
    std::string gname = asString(pyName);
    spgycs[j] = qf::market().yieldCurves().get(gname);
    QF_ASSERT(spgycs[j], "error: growth yield curve " + gname + " not found");
  }

  qf::Vector divYields = asVector(pyDivYields);
  qf::Vector vols      = asVector(pyVolatilities);
  qf::Vector fxVols    = asVector(pyFxVols);
  qf::Vector correls   = asVector(pyCorrels);
  qf::Matrix correlMat = asMatrix(pyCorrelMatrix);

  QF_ASSERT(divYields.size() == nassets, "error: divyields size mismatch");
  QF_ASSERT(vols.size()      == nassets, "error: volatilities size mismatch");
  QF_ASSERT(fxVols.size()    == nassets, "error: fxvols size mismatch");
  QF_ASSERT(correls.size()   == nassets, "error: correls size mismatch");
  for (size_t j = 0; j < nassets; ++j) {
    QF_ASSERT(correls[j] >= -1.0 && correls[j] <= 1.0,
              "error: each asset-FX correlation must lie in [-1, 1]");
    QF_ASSERT(fxVols[j] >= 0.0,
              "error: each fxvol must be non-negative");
  }

  qf::McParams mcparams = asMcParams(pyMcParams);
  unsigned long npaths  = asInt(pyNPaths);

  // create the product
  qf::SPtrProduct spprod(new qf::WorstOfDigitalCallPut(payoffType, strike, timeToFix, timeToExp, nassets));

  // create the pricer
  qf::MultiAssetBsMcQuantoPricer bsmcpricer(spprod, spdyc, spgycs, divYields, vols, fxVols, correls, spots, correlMat, mcparams);

  // create the statistics calculator
  qf::MeanVarCalculator<double *> sc(bsmcpricer.nVariables());
  // run the simulation
  bsmcpricer.simulate(sc, npaths);
  // collect results
  qf::Matrix const & results = sc.results();
  // read out results
  double mean = results(0, 0);
  double stderror = results(1, 0);
  stderror = std::sqrt(stderror / sc.nSamples());

  // write mean and standard error into a Python dictionary
  PyObject* ret = PyDict_New();
  int ok = PyDict_SetItem(ret, asPyScalar("Mean"), asPyScalar(mean));
  PyDict_SetItem(ret, asPyScalar("StdErr"), asPyScalar(stderror));
  return ret;

PY_END;
}

static
PyObject*  pyQfBasketQEuroBSMC(PyObject* pyDummy, PyObject* pyArgs)
{
PY_BEGIN;
  PyObject* pyPayoffType(NULL);
  PyObject* pyStrike(NULL);
  PyObject* pyTimeToExp(NULL);
  PyObject* pySpots(NULL);
  PyObject* pyWeights(NULL);
  PyObject* pyDiscountCrv(NULL);
  PyObject* pyGrowthCrvs(NULL);
  PyObject* pyDivYields(NULL);
  PyObject* pyVolatilities(NULL);
  PyObject* pyFxVols(NULL);
  PyObject* pyCorrels(NULL);
  PyObject* pyCorrelMatrix(NULL);
  PyObject* pyMcParams(NULL);
  PyObject* pyNPaths(NULL);


  if (!PyArg_ParseTuple(pyArgs, "OOOOOOOOOOOOOO",
        &pyPayoffType, &pyStrike, &pyTimeToExp, &pySpots, &pyWeights,
        &pyDiscountCrv, &pyGrowthCrvs, &pyDivYields, &pyVolatilities,
        &pyFxVols, &pyCorrels, &pyCorrelMatrix, &pyMcParams, &pyNPaths))
    return NULL;

  int    payoffType = asInt(pyPayoffType);
  double strike     = asDouble(pyStrike);
  double timeToExp  = asDouble(pyTimeToExp);
  qf::Vector spots  = asVector(pySpots);
  qf::Vector weights = asVector(pyWeights);
  size_t nassets    = spots.size();

  std::string dname = asString(pyDiscountCrv);
  qf::SPtrYieldCurve spdyc = qf::market().yieldCurves().get(dname);
  QF_ASSERT(spdyc, "error: discount yield curve " + dname + " not found");

  // parse list of growth-curve names, one per asset
  QF_ASSERT(PyList_Check(pyGrowthCrvs),
            "error: growthcrvs must be a Python list");
  QF_ASSERT(static_cast<size_t>(PyList_Size(pyGrowthCrvs)) == nassets,
            "error: need one growth curve per asset");
  std::vector<qf::SPtrYieldCurve> spgycs(nassets);
  for (size_t j = 0; j < nassets; ++j) {
    PyObject* pyName = PyList_GetItem(pyGrowthCrvs, j);
    std::string gname = asString(pyName);
    spgycs[j] = qf::market().yieldCurves().get(gname);
    QF_ASSERT(spgycs[j], "error: growth yield curve " + gname + " not found");
  }

  qf::Vector divYields = asVector(pyDivYields);
  qf::Vector vols      = asVector(pyVolatilities);
  qf::Vector fxVols    = asVector(pyFxVols);
  qf::Vector correls   = asVector(pyCorrels);
  qf::Matrix correlMat = asMatrix(pyCorrelMatrix);

  QF_ASSERT(divYields.size() == nassets, "error: divyields size mismatch");
  QF_ASSERT(vols.size()      == nassets, "error: volatilities size mismatch");
  QF_ASSERT(fxVols.size()    == nassets, "error: fxvols size mismatch");
  QF_ASSERT(correls.size()   == nassets, "error: correls size mismatch");
  for (size_t j = 0; j < nassets; ++j) {
    QF_ASSERT(correls[j] >= -1.0 && correls[j] <= 1.0,
              "error: each asset-FX correlation must lie in [-1, 1]");
    QF_ASSERT(fxVols[j] >= 0.0,
              "error: each fxvol must be non-negative");
  }

  qf::McParams mcparams = asMcParams(pyMcParams);
  unsigned long npaths  = asInt(pyNPaths);

  // create the product
  qf::SPtrProduct spprod(new qf::BasketEuropeanCallPut(payoffType, strike, timeToExp, weights));

  // create the pricer
  qf::MultiAssetBsMcQuantoPricer bsmcpricer(spprod, spdyc, spgycs, divYields, vols, fxVols, correls, spots, correlMat, mcparams);

  // create the statistics calculator
  qf::MeanVarCalculator<double *> sc(bsmcpricer.nVariables());
  // run the simulation
  bsmcpricer.simulate(sc, npaths);
  // collect results
  qf::Matrix const & results = sc.results();
  // read out results
  double mean = results(0, 0);
  double stderror = results(1, 0);
  stderror = std::sqrt(stderror / sc.nSamples());

  // write mean and standard error into a Python dictionary
  PyObject* ret = PyDict_New();
  int ok = PyDict_SetItem(ret, asPyScalar("Mean"), asPyScalar(mean));
  PyDict_SetItem(ret, asPyScalar("StdErr"), asPyScalar(stderror));
  return ret;

PY_END;
}

