int m_size = nums.size();
        int mid = m_size / 2;

        int curr = mid;

        int lowb = 0;
        int uppb = m_size - 1;

        int it = 1;

        while(nums[curr] != target || uppb <= lowb){

            if(nums[curr] > target){
                // from the first element (index 0) to mid
                uppb = curr;

            }

            else{ // curr < target
                // from mid to end
                lowb = curr;
            }

            curr = (uppb - lowb) / 2;

            // print lower bound, print upper bound, print curr
            cout << "Iteration " << it++ << ":" << endl;
            cout << "Curr: " << curr << endl;
            cout << "LB: " << lowb << endl;
            cout << "UB: " << uppb << endl;
        }

        if(nums[curr] == target)
                return curr;

        return -1;
    }