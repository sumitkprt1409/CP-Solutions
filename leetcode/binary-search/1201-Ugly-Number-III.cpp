
class Solution {
public:
    long long lcmLL(long long a, long long b) {
        return (a / gcd(a, b)) * b;
    }

    int nthUglyNumber(int n, int a, int b, int c) {
        long long ab = lcmLL(a, b);
        long long ac = lcmLL(a, c);
        long long bc = lcmLL(b, c);
        long long abc = lcmLL(ab, c);

        long long low = 1, high = 2e9;

        while(low <= high) {
            long long mid = low + (high - low) / 2;

            long long cnt = mid/a + mid/b + mid/c
                          - mid/ab - mid/ac - mid/bc
                          + mid/abc;

            if(cnt >= n) {
                high = mid - 1;
            }
            else {
                low = mid + 1;
            }
        }

        return (int)low;
    }
};
