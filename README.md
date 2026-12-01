# Quanto Option Pricing in C++

Pricing **European quanto options**, where the underlying is in a foreign currency but the payoff is settled in the domestic currency at a fixed FX rate. We use three independent numerical methods, which cross-check each other, and extend them to **multi-currency baskets** and **worst-of digitals**.

Final project for *QFGB 8960 – Advanced C++ for Finance*, Fordham University (Spring 2026).
**Authors:** Alex Wong · Samson Lam

> This repository contains **our extension code only**. It was built on top of `qflib`, the course's C++ quant library, which is not included. The code here is for reading and review, not a standalone build.

---

## The Quanto Adjustment

Under the domestic measure, the asset picks up a correlation-dependent drift term:

$$\frac{dS_t}{S_t} = (r_f - q + \rho\,\sigma_S\,\sigma_Q)\,dt + \sigma_S\,dW_t^d$$

This works like Black–Scholes with an **effective dividend yield** $q' = r_d - r_f + q - \rho\sigma_S\sigma_Q$. The derivation is in the [technical document](docs/technical_document.pdf).

## What We Built

| Method | Component | Products |
|---|---|---|
| **Closed form** | `quantoFwdPrice`, `quantoEuropeanOptionBS` | Quanto forward, European call/put |
| **Monte Carlo** | `BsMcQuantoPricer` | Single-asset quanto European |
| **Monte Carlo** | `MultiAssetBsMcQuantoPricer` | Baskets where **each asset has its own currency, FX vol and asset-FX correlation**, with a correlated asset-asset matrix |
| **Finite-difference PDE** | Crank–Nicolson solver with quanto drift (binding in `python_bindings/py_quanto_pde.hpp`) | Single-asset quanto European |
| **Products** | `BasketEuropeanCallPut`, `WorstOfDigitalCallPut` | Basket options, worst-of digitals |
| **Python bindings** | CPython C API wrappers | `qFwdPrice`, `qEuroBS`, `qEuroBSMC`, `qEuroBSPDE`, `qBasketEuroBSMC`, `qWorstofDigiBSMC` |

## Validation

| Test | Result |
|---|---|
| **Zero-strike limit** ($K \to 0$) | All three methods converge to the discounted quanto forward (error $\sim 10^{-6}$ at $K = 10^{-6}$) |
| **Quanto put-call parity** | Max residual **1.4 × 10⁻¹¹** across a 3×3 grid of $(T, K)$ |
| **PDE convergence** | Empirical rate $N^{-1.99}$ vs. theoretical $N^{-2}$ (Crank–Nicolson) |
| **MC convergence** | Std. error $\propto N^{-0.50}$, consistent with the CLT. Error vs. closed form is 0.0019 at 10⁶ paths |
| **Basket N=1 reduction** | Multi-asset pricer matches the single-asset pricer exactly (same seed) |

![Convergence](images/convergence.png)

## Key Findings

**1. Asset-FX correlation moves the drift.** Higher ρ raises the quanto-adjusted forward, so calls go up and puts go down, roughly linearly in ρ. All three methods agree across ρ ∈ [−0.9, 0.9].

![FX correlation](images/fx_correlation.png)

**2. Diversification makes baskets cheaper.** A 3-asset quanto basket call (ρ_aa = 0.5) prices at **9.23**, against **10.96** for the weighted average of single-asset calls. That's **15.8% cheaper**, because the basket has lower effective variance.

![Diversification](images/diversification.png)

**3. The two correlations act through different channels.** Asset-FX correlation shifts the **drift** of each asset. Asset-asset correlation changes the **variance** of the basket. Both raise basket call prices, as the joint grid shows.

![Joint correlation](images/joint_correlation.png)

## Repository Structure

```
src/
  pricers/
    quantopricers.{hpp,cpp}               # closed-form quanto forward & European option
    bsmcquantopricer.{hpp,cpp}            # single-asset quanto Monte Carlo
    multiassetbsmcquantopricer.{hpp,cpp}  # multi-currency basket Monte Carlo
  products/
    basketeuropeancallput.hpp
    worstofdigitalcallput.hpp
python_bindings/                          # CPython C API wrappers for the above
notebooks/quanto_pricing.ipynb            # full analysis, tests and charts
docs/technical_document.pdf               # derivations and methodology
```

## Tech

C++20 · CPython C API · Armadillo (linear algebra) · CMake · Python (NumPy, pandas, Matplotlib)

## Acknowledgments

Built on `qflib`, the course library by Prof. Michael Sotiropoulos (Fordham University). Library code is not reproduced here.
