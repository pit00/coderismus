/* https://projecteuler.net/problem=27 */
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define PRIME_TOTAL 1750
long long primes[PRIME_TOTAL] = {2, 3}; // first + second primes, rest is 0
long long prime_cur = 4;
int prime_pos = 2;

bool is_prime(long long prime){
    if (prime < 2) return false;
    
    bool is = true;
    int i = 0;
    
    if(prime_cur > prime){
        for(int k = 0; k < prime_pos; k++){
            if(primes[k] == prime)
                return true;
        }
        return false;
    }
    
    while(prime_cur <= prime){
        while(primes[i] <= prime_cur / primes[i]){ // stay here to test if prime [+], or break [-]
            if (prime_cur % primes[i] == 0){ // not prime: negative
                is = false;
                break;
            }
            i++;
            // prime: positive
        }
        i = 0; // reset
        
        if(is){
            if (prime_pos >= PRIME_TOTAL){
                printf("FULL (%lld)", prime_cur);
                exit(1);
            }
            
            primes[prime_pos] = prime_cur;
            prime_pos++;
            
            // Found
            if (prime_cur == prime){
                return true;
            }
        }
        
        is = true;
        prime_cur++;
    }
    
    return false;
}

int quad_aux(int a, int b) {
    long long prime;
    int n = 0;
    while(1){
        prime = (long long)n * n + (long long)n * a + b;
        if(!is_prime(prime))
            return(n);
        n++;
    }
}

int quad(void) {
    int final = 0, total, prod;
    
    // b: 2 to 1000 - must be prime, because when n = 0, prime == b
    for(int b = 2; b <= 1000; b++){
        if (!is_prime(b)) // skip when b is not prime
            continue;
        
        // a: -999 to 999
        for(int a = -999; a < 1000; a++){
            total = quad_aux(a, b);
            if (total > final){
                final = total;
                prod = a * b;
            }
        }
    }
    
    return prod;
}

int main(void){
    assert(quad() == -59231);
    /* Other 2 math improv can be done
    when n=1 -> even/odd
    when n=b -> reduce
    */
    
    return 0;
}
