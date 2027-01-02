// Regression test for fix-heap-buffer-overflow-in-getters.patch. On Linux the
// invalid writes are only reported when this is run under valgrind.
#include <cmath>
#include <iostream>
// eMELA/analytics.hh of eMELA v1.0.1 uses std::vector without including it
#include <vector>

#include "eMELA/analytics.hh"
#include "eMELA/eMELA.hh"

int main()
{
  eMELA::QuickInitialize();

  // The electron PDF switches to the analytical asymptotic solution, which is
  // what calls the getters, for 1-x below 1e-8 (omxcut in src/cpp/emela.cc)
  const double omx = 1e-10;
  const double x = 1.0 - omx;
  const double Q = 100.0;
  const double pdf = eMELA::CodePdf(11, x, omx, Q);
  std::cout << "Electron PDF at (1-x=" << omx << ",Q=" << Q << ") = " << pdf << std::endl;

  // GetC4 is not called by the library itself, so call all four directly
  const double getters = eMELA::GetC2(0) + eMELA::GetC4(0) + eMELA::Getb0(0) + eMELA::Getb1(0);

  // NaN and Inf propagate through the sum
  return std::isfinite(pdf + getters) ? 0 : 1;
}
