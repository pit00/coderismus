/* https://projecteuler.net/problem=33 */
#include <assert.h>
// #include <stdio.h>

// Greatest common divisor
int gcd(int n, int d) {
    int aux;
    while(d != 0){
        aux = d;
        d = n % d;
        n = aux;
    }
    return n;
}

int cancelling(void){
    // all cases that div is < 1
    double calc;
    int n1, n2, d1, d2, p1 = 1, p2 = 1;
    
    for(int i = 10; i < 100; i++){
        for(int j = 10; j < 100; j++){
            calc = (double)i / j;
            if(calc < 1){
                n1 = i / 10;
                n2 = i % 10;
                d1 = j / 10;
                d2 = j % 10;
                
                if (n1 != n2 && d1 != d2){
                    if (n2 == d1 && n1 != d2){ // ⤢
                        if(calc == (double)n1 / d2){
                            // printf("%d/%d = %d/%d = %f\n\n", i, j, n1, d2, calc);
                            p1 *= n1;
                            p2 *= d2;
                        }
                    }
                    else if (n1 == d2 && n2 != d1){ // ⤡
                        if(calc == (double)n2 / d1){
                            // printf("%d/%d = %d/%d = %f\n\n", i, j, n2, d1, calc);
                            p1 *= n2;
                            p2 *= d1;
                        }
                    }
                    else if (n1 == d1 && n2 != d2){ // ↕
                        if(calc == (double)n2 / d2){
                            // printf("%d/%d = %d/%d = %f\n\n", i, j, n2, d2, calc);
                            p1 *= n2;
                            p2 *= d2;
                        }
                    }
                    else if (n2 == d2 && n1 != d1){ // ↕
                        if(n2 != 0 && calc == (double)n1 / d1){ // remove trivial
                            // printf("%d/%d = %d/%d = %f\n\n", i, j, n1, d1, calc);
                            p1 *= n1;
                            p2 *= d1;
                        }
                    }
                }
            }
        }
    }
    
    // printf("%d/%d\n", p1, p2);
    p2 /= gcd(p1, p2);
    return p2;
}

int main(void){
    assert(cancelling() == 100);
    
    return 0;
}
