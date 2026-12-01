class Solution {
public:

    long long findugly(long long x, int a, int b, int c) {
        long long ab = lcm((long long)a, (long long)b);
        long long bc = lcm((long long)b, (long long)c);
        long long ca = lcm((long long)c, (long long)a);
        long long abc = lcm(ab, (long long)c);

        return x/a + x/b + x/c
             - x/ab - x/bc - x/ca
             + x/abc;
    }
    int nthUglyNumber(int n, int a, int b, int c) {
        long long low = 1 ;
        long long high = 2*1e9 ;

        while(low < high){
            long long mid = low + (high - low)/2 ;
            if(findugly(mid , a , b , c) >= n) high = mid ;
            else  low = mid + 1 ;
        }
        return low ;
    }
};