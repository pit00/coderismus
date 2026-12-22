/* https://projecteuler.net/problem=28 */
#include <assert.h>

int diagonals(int dim) {
    int total = 0;
    
    // Odd-size matrix pattern calc
    if(dim % 2 != 0){
        total++; // dim == 1
        
        while (dim > 1) {
            int pivot = dim * dim; // ↗
            long dif = dim - 1; // distance of a near diagonal pair
            
            total += pivot; // ↗
            total += pivot - dif; // ↖
            total += pivot - (dif * 2); // ↙
            total += pivot - (dif * 3); // ↘
            
            dim -= 2; // next odd-size
        }
    }
    else{
        // Even-size matrix pattern calc
        while (dim > 1) {
            int pivot = dim * dim; // ↙
            long dif = dim - 1;
            
            total += pivot - (dif * 2); // ↗
            total += pivot - (dif * 3); // ↖
            total += pivot; // ↙
            total += pivot - dif; // ↘
            
            dim -= 2; // next odd-size
        }
    }
    
    return total;
}

int main(void){
    /*
    21 22 23 24 25
    20 07 08 09 10
    19 06 01 02 11
    18 05 04 03 12
    17 16 15 14 13
    */
    
    // d = n-1
    // order: ↗ + ↖ + ↙ + ↘
    
    // odd1 = 01 (always)
    // odd3 = 09 + 07 + 05 + 03
    // odd5 = 25 + 21 + 17 + 13
    // ↖↗ -d
    // ↖↙ -d
    // ↙↘ -d
    // pivot is ↗ (n*n)
    
    // even2 = 02 + 01 + 04 + 03
    // even4 = 10 + 07 + 16 + 13
    // ↖↗ -d
    // ↖↙ +d*3
    // ↙↘ -d
    // pivot is ↙ (n*n)
    
    assert(diagonals(5) == 101);
    assert(diagonals(1001) == 669171001);
    assert(diagonals(4) == 56);
    assert(diagonals(6) == 170);
    assert(diagonals(8) == 384);
    
    return 0;
}
