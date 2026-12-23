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
    vector<string> binaryTreePaths(TreeNode* root) {
        vector<string> result;
        dfsBacktrack(root, "", result);
        return result;
    }

    void dfsBacktrack(TreeNode* node, string path, vector<string>& result) {
        //! We've explored beyond our tree - do nothing
        if (node == nullptr) return;

        //! Track the number of characters added to path so we can (backtrack) erase them after
        const int kBeforeSize = path.size();

        //! We've reached a leaf node
        //! Store this path in our solution and return
        path += to_string(node->val);;
        if (node->left == nullptr &&
            node->right == nullptr) {
            result.push_back(path);
            return;
        }

        //! There is atleast one child node, add the pointer for our path string
        path += "->";
        //! Consider each path
        dfsBacktrack(node->left, path, result);
        dfsBacktrack(node->right, path, result);
        
        //! Backtrack our path additions from this step now that we're finished exploring 
        path.erase(kBeforeSize);
    }
};
