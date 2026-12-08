#include <bits/stdc++.h>
using namespace std;
 
int n;
int keys[100];
int freq[100];
long long cost[100][100];
int root[100][100];
 
long long sumFreq(int i, int j)
{
    long long s = 0;
    for (int k = i; k <= j; k++)
        s += freq[k];
    return s;
}
 
void computeOBST()
{
    for (int i = 1; i <= n; i++)
    {
        cost[i][i] = freq[i];
        root[i][i] = i;
    }
 
    for (int len = 2; len <= n; len++)
    {
        for (int i = 1; i <= n - len + 1; i++)
        {
            int j = i + len - 1;
            cost[i][j] = LLONG_MAX;
            long long fsum = sumFreq(i, j);
 
            for (int r = i; r <= j; r++)
            {
                long long left  = (r > i) ? cost[i][r - 1] : 0;
                long long right = (r < j) ? cost[r + 1][j] : 0;
                long long total = left + right + fsum;
 
                if (total < cost[i][j])
                {
                    cost[i][j] = total;
                    root[i][j] = r;
                }
            }
        }
    }
}
 
void printTree(int i, int j, int parentKey, const string &pos)
{
    if (i > j)
        return;
 
    int r = root[i][j];
 
    if (parentKey == -1)
        cout << "Root        : " << keys[r] << endl;
    else
        cout << pos << " of " << parentKey << "  : " << keys[r] << endl;
 
    printTree(i, r - 1, keys[r], "Left child ");
    printTree(r + 1, j, keys[r], "Right child");
}
 
int main()
{
    cout << "Enter number of keys: ";
    cin >> n;
 
    cout << "Enter keys in sorted (ascending) order:\n";
    for (int i = 1; i <= n; i++)
        cin >> keys[i];
 
    cout << "Enter search frequency/probability for each key:\n";
    for (int i = 1; i <= n; i++)
        cin >> freq[i];
 
    computeOBST();
 
    cout << "\nCost table (cost[i][j] = optimal search cost for keys i..j)\n";
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= n; j++)
        {
            if (j < i)
                cout << setw(6) << "-";
            else
                cout << setw(6) << cost[i][j];
        }
        cout << endl;
    }
 
    cout << "\nMinimum cost of Optimal Binary Search Tree = " << cost[1][n] << endl;
 
    cout << "\nStructure of Optimal Binary Search Tree:\n";
    printTree(1, n, -1, "");
 
    return 0;
}
