class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        long long totalSum = 0 ;
        int n = nums.size() ;
        for(int i = 0 ;  i < nums.size() ; i++){
            totalSum += nums[i] ;
        }
        
        long long minDiff = INT_MAX ;
        long long index = INT_MAX ;
        long long prefSum = 0 ;
        long long suffSum = totalSum ;

        for(int i = 0 ; i < nums.size() ; i++){
            prefSum += nums[i] ;
            long long a = prefSum/(i+1) ;
            suffSum -= nums[i] ;
            long long b = 0 ;
            if(i != n - 1){
                b = suffSum/(n-i-1) ;
            }
            long long currDiff = abs(a - b) ;
            
            if(currDiff < minDiff){
                minDiff = currDiff ;
                index = i ;
            }
        }
        return index ;
    }
};