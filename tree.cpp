#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> tree(n);
    for (int i = 0; i < n; ++i) cin >> tree[i];
    for (int i = 0; i < n; ++i)
        cout << tree[i] << (i + 1 < n ? ' ' : '\n');
    return 0;
}
