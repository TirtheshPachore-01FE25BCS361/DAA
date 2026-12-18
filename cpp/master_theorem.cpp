#include <iostream>
#include <iomanip>
#include <cmath>
#include <string>
#include <sstream>

using namespace std;

// Evaluates recurrences of the form T(n) = a * T(n / b) + c * n^q * (log2 n)^k
// using the Master Theorem (CLRS 4th ed., Theorem 4.1 & Case 2 polylog extension).
struct MasterResult {
    bool applicable;
    int caseNumber; // 1, 2, 3, or 0 if not applicable
    double criticalExponent;
    string bound;
    string explanation;
};

MasterResult analyzeMasterTheorem(double a, double b, double q, double k) {
    const double EPS = 1e-9;

    if (a < 1.0 - EPS || b <= 1.0 + EPS) {
        return {
            false, 0, 0.0, "N/A",
            "Precondition violated: Master Theorem requires a >= 1 and b > 1."
        };
    }
    if (q < -EPS) {
        return {
            false, 0, log(a) / log(b), "N/A",
            "Invalid f(n): polynomial exponent q must be non-negative."
        };
    }

    double p = log(a) / log(b); // Critical exponent log_b(a)

    // Helper to format exponent cleanly
    auto fmtExp = [](double val) -> string {
        if (fabs(val - round(val)) < 1e-6) {
            long long iv = llround(val);
            if (iv == 0) return "";
            if (iv == 1) return "n";
            return "n^" + to_string(iv);
        }
        ostringstream oss;
        oss << fixed << setprecision(3) << val;
        return "n^" + oss.str();
    };

    // Case 1: f(n) = O(n^(p - eps)) => q < p (even with polylog factors)
    if (q < p - EPS) {
        string poly = fmtExp(p);
        if (poly.empty()) poly = "1";
        return {
            true, 1, p, "Theta(" + poly + ")",
            "Case 1: f(n) is polynomially smaller than n^log_b(a) since q < p."
        };
    }

    // Case 2: q == p, compare logarithmic exponent k
    if (fabs(q - p) <= EPS) {
        string base = fmtExp(p);
        if (k >= -EPS) {
            double kNew = k + 1.0;
            string logPart = (fabs(kNew - 1.0) < 1e-6)
                ? "log n"
                : "log^" + to_string(llround(kNew)) + " n";
            string term = base.empty() ? logPart : (base + " " + logPart);
            return {
                true, 2, p, "Theta(" + term + ")",
                "Case 2: f(n) = Theta(n^p log^k n) with k >= 0; multiply by log n."
            };
        } else if (fabs(k + 1.0) <= EPS) {
            // Boundary extension (not in basic 3-case Master Theorem, solvable by recursion tree / Akra-Bazzi)
            string term = base.empty() ? "log log n" : (base + " log log n");
            return {
                false, 0, p, "Theta(" + term + ") [via recursion tree]",
                "Gap case (k = -1): basic Master Theorem does not apply directly; recursion tree yields log log n."
            };
        } else {
            // k < -1: sum of log^k levels converges, leaving leaf cost Theta(n^p)
            string term = base.empty() ? "1" : base;
            return {
                false, 0, p, "Theta(" + term + ") [via recursion tree]",
                "Gap case (k < -1): sub-logarithmic factor decays; not covered by standard 3-case Master Theorem."
            };
        }
    }

    // Case 3: q > p => f(n) = Omega(n^(p + eps)); check regularity a * f(n/b) <= c * f(n)
    // For f(n) = n^q * (log2 n)^k with q > p and k >= 0:
    // a * f(n/b) / f(n) = (a / b^q) * ((log2 n - log2 b) / log2 n)^k -> a / b^q as n -> infinity.
    double regRatio = a / pow(b, q);
    if (k < -EPS) {
        return {
            false, 0, p, "Check manually",
            "Negative log exponent with q > p requires direct regularity verification."
        };
    }
    if (regRatio < 1.0 - EPS) {
        string base = fmtExp(q);
        string logPart = "";
        if (fabs(k) > EPS) {
            logPart = (fabs(k - 1.0) < 1e-6)
                ? " log n"
                : " log^" + to_string(llround(k)) + " n";
        }
        return {
            true, 3, p, "Theta(" + base + logPart + ")",
            "Case 3: f(n) is polynomially larger than n^p and regularity holds (a / b^q = "
                + to_string(regRatio) + " < 1)."
        };
    }

    return {
        false, 0, p, "N/A",
        "Regularity condition failed for Case 3."
    };
}

int main() {
    double a, b, q, k;
    cout << "Enter a, b, q, k for T(n) = a*T(n/b) + n^q*(log2 n)^k: ";
    if (!(cin >> a >> b >> q >> k)) return 0;

    MasterResult res = analyzeMasterTheorem(a, b, q, k);
    cout << fixed << setprecision(4);
    cout << "Critical exponent p = log_b(a) = " << res.criticalExponent << "\n";
    cout << "Applicable: " << (res.applicable ? "Yes (Case " + to_string(res.caseNumber) + ")" : "No") << "\n";
    cout << "Asymptotic bound: " << res.bound << "\n";
    cout << "Reason: " << res.explanation << "\n";
    return 0;
}
