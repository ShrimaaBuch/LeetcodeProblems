#include <climits>
#include <string>

using namespace std;

class Solution {
public:
    int myAtoi(string s) {
        int n = static_cast<int>(s.size());
        int i = 0;

        // 1. Ignore leading whitespace
        while (i < n && s[i] == ' ') {
            ++i;
        }

        // 2. Determine sign
        int sign = 1;
        if (i < n && (s[i] == '-' || s[i] == '+')) {
            if (s[i] == '-') {
                sign = -1;
            }
            ++i;
        }

        // 3. Convert digits and clamp on 32-bit signed overflow
        long long res = 0;
        while (i < n && s[i] >= '0' && s[i] <= '9') {
            int digit = s[i] - '0';
            res = res * 10 + digit;

            if (sign == 1 && res > INT_MAX) {
                return INT_MAX;
            }
            if (sign == -1 && -res < INT_MIN) {
                return INT_MIN;
            }
            ++i;
        }

        return static_cast<int>(sign * res);
    }
};