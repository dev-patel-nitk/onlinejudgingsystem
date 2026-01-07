#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> nums(n);
    for (int i = 0; i < n; ++i) cin >> nums[i];
    int target;
    cin >> target;

    unordered_map<int, int> seen;
    for (int i = 0; i < n; ++i) {
        int need = target - nums[i];
        if (seen.count(need)) {
            cout << seen[need] << " " << i;
            return 0;
        }
        seen[nums[i]] = i;
    }
    cout << "No solution";
    return 0;
}
