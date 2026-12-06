class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) {
        vector<int> ans ;
        for(int i = 0 ;  i < nums.size() ; i++){
            for(int j = 0 ;  j < nums.size() ; j++){
                if(i == j) continue ;
                if(nums[j] == target - nums[i]){
                    ans.push_back(i) ;
                    ans.push_back(j) ;
                    return ans ;
                }
            }
        }
        return ans ;
    }
};