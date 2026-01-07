#include <iostream>
#include <vector>
#include <climits>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> arr(n);
    for (int i = 0; i < n; ++i) cin >> arr[i];

    int max_so_far = arr[0], curr = arr[0];
    for (int i = 1; i < n; ++i) {
        curr = max(arr[i], curr + arr[i]);
        max_so_far = max(max_so_far, curr);
    }

    cout << max_so_far;
    return 0;
}
