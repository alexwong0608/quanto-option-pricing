// Python bindings (CPython C API) for the quanto pricers.
// Extracted from qflib/pyqflib — our additions only; requires the qflib course library to build.

static
PyObject*  pyQfQFwdPrice(PyObject* pyDummy, PyObject* pyArgs)
{
PY_BEGIN;

  PyObject* pySpot(NULL);
  PyObject* pyTimeToExp(NULL);
  PyObject* pyIntRate(NULL);
  PyObject* pyDivYield(NULL);
  PyObject* pyAssetVol(NULL);
  PyObject* pyFxVol(NULL);
  PyObject* pyCorrel(NULL);

  if (!PyArg_ParseTuple(pyArgs, "OOOOOOO", &pySpot, &pyTimeToExp, &pyIntRate, 
    &pyDivYield, &pyAssetVol, &pyFxVol, &pyCorrel))
    return NULL;

  double spot = asDouble(pySpot);
  double timeToExp = asDouble(pyTimeToExp);
  double intRate = asDouble(pyIntRate);
  double divYield = asDouble(pyDivYield);
  double assetvol = asDouble(pyAssetVol);
  double fxvol = asDouble(pyFxVol);
  double correl = asDouble(pyCorrel);

  double qfwd = qf::quantoFwdPrice(spot, timeToExp, intRate, divYield,
    assetvol, fxvol, correl);

  return asPyScalar(qfwd);
PY_END;
}

static
PyObject*  pyQfQEuroBS(PyObject* pyDummy, PyObject* pyArgs)
{
PY_BEGIN;

  PyObject* pyPayoffType(NULL);
  PyObject* pySpot(NULL);
  PyObject* pyStrike(NULL);
  PyObject* pyTimeToExp(NULL);
  PyObject* pyDiscRate(NULL);
  PyObject* pyGrowthRate(NULL);
  PyObject* pyDivYield(NULL);
  PyObject* pyVolatility(NULL);
  PyObject* pyFxVol(NULL);
  PyObject* pyCorrel(NULL);

  if (!PyArg_ParseTuple(pyArgs, "OOOOOOOOOO", &pyPayoffType, &pySpot, &pyStrike,
    &pyTimeToExp, &pyDiscRate, &pyGrowthRate, &pyDivYield, &pyVolatility, &pyFxVol, &pyCorrel))
    return NULL;

  int payoffType = asInt(pyPayoffType);
  double spot = asDouble(pySpot);
  double strike = asDouble(pyStrike);
  double timeToExp = asDouble(pyTimeToExp);
  double discRate = asDouble(pyDiscRate);
  double growthRate = asDouble(pyGrowthRate);
  double divYield = asDouble(pyDivYield);
  double vol = asDouble(pyVolatility);
  double fxVol = asDouble(pyFxVol);
  double correl = asDouble(pyCorrel);

  double price = qf::quantoEuropeanOptionBS(payoffType, spot, strike, timeToExp,
    discRate, growthRate, divYield, vol, fxVol, correl);

  return asPyScalar(price);
PY_END;
}

