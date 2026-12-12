class Solution {
public:
    int divide(int dividend, int divisor) {
        if (dividend == INT_MIN && divisor == -1) {
            return INT_MAX;
        }

        bool negative = (dividend < 0) != (divisor < 0);

        // Use long long so negating INT_MIN is safe.
        long long remaining = dividend;
        long long d = divisor;
        if (remaining < 0) remaining = -remaining;
        if (d < 0) d = -d;

        long long quotient = 0;

        while (remaining >= d) {
            long long chunk = d;
            long long multiple = 1;

            while (remaining >= (chunk << 1)) {
                chunk <<= 1;
                multiple <<= 1;
            }

            remaining -= chunk;
            quotient += multiple;
        }

        if (negative) quotient = -quotient;
        return static_cast<int>(quotient);
    }
};