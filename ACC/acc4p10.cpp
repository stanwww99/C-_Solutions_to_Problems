#include <iostream>
#include <cmath>

bool f(int n) {
    if (n < 0) return false; // Negative numbers cannot be expressed as the sum of squares
    
    for (int i = 2; i * i <= n; ++i) {
        if (n % i == 0) {
            int count = 0;
            while (n % i == 0) {
                ++count;
                n /= i;
            }
            if (i % 4 == 3 && (count % 2 != 0)) {
                return false;
            }
        }
    }
    
    // If remaining n is greater than 1 and of the form 4k + 3, it must be raised to an even power
    return n % 4 != 3;
}