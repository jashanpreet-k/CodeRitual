class Solution {
public:
    string kthDistinct(vector<string>& arr, int k) {
        int n =  arr.size();
        vector<string> only;

        for(int i=0;i<n;i++){
            string current = arr[i];
            bool isonly = true;

            for(int j=0;j<n;j++){
                if(i==j) continue;
                if(arr[j] == current){
                    isonly = false;
                    break;
                }
            }

            if(isonly ){
                only.push_back(current);
            }

        }

       if(only.size()<k){
        return "";
       }
        return only[k-1];
    }
};