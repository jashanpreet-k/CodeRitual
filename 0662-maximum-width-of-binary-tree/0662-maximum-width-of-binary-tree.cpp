class Solution {
public:
    int widthOfBinaryTree(TreeNode* root) {
        if (!root) return 0;

        queue<pair<TreeNode*, unsigned long long>> queue;
        queue.push({root, 0});

        unsigned long long maxWidth = 0;

        while (!queue.empty()) {

            unsigned long long L = queue.front().second;
            unsigned long long R = queue.back().second;

            maxWidth = max(maxWidth, R - L + 1);

            int n = queue.size();

            while (n--) {
                TreeNode* curr = queue.front().first;
                unsigned long long idx = queue.front().second;
                queue.pop();

                if (curr->left) {
                    queue.push({curr->left, 2 * idx + 1});
                }

                if (curr->right) {
                    queue.push({curr->right, 2 * idx + 2});
                }
            }
        }

        return maxWidth;
    }
};