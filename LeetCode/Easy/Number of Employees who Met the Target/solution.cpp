class Solution {
public:
    int numberOfEmployeesWhoMetTarget(vector<int>& hours, int target) {
        sort(hours.begin(),hours.end());
        
        auto lb = lower_bound(hours.begin(), hours.end(),target);

        if(lb == hours.end()){
            return 0;

        }
        return hours.size() - (lb - hours.begin());
    
    } 
};