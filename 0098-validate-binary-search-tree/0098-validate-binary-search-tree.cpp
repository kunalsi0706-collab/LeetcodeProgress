/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:

    bool BSTcheck(TreeNode* root , long long minVal , long long maxVal){
        if(!root) return true ;

        if(root -> val <= minVal || root -> val >= maxVal) return false ;
        return BSTcheck(root -> left , minVal , root -> val) && BSTcheck(root -> right , root -> val , maxVal) ;
    }
    bool isValidBST(TreeNode* root) {
        long long a = LLONG_MIN , b = LLONG_MAX ;
        return BSTcheck(root , a , b) ;
    }
};