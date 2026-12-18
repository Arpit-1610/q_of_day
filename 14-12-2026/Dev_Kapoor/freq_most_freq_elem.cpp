#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

void init(vector<int> *p1,int *p2 );
int maxFreq(vector<int> arr,int k );
int main(){
    int k = 0;
    vector<int> elems;

    init(&elems,&k);

    cout << maxFreq(elems,k);
    return 0;
}

void init(vector<int> *p1,int *p2 ){
    int ec;
    cin >> ec;
    p1->resize(ec);
    int temp;
    for (size_t i = 0; i < ec; i++)
    {
        cin >> temp;
        (*p1)[i] = temp;
    }
    cin >> temp;
    *p2 = temp;
}

int maxFreq(vector<int> arr,int k ){

    sort(arr.begin(),arr.end());

    int curMax = 1;
    int len = size(arr);

    for (size_t i = 0; i < len; i++)
    {
        int freq = 1;
        int tk = k;
        for (size_t j = i + 1; j < len; j++)
        {
            int cost = (arr[j] - arr[j - 1]);
            if (tk < cost) break;
            freq++;
            tk -= cost;
        }
        if (freq > curMax) curMax = freq;
    }
    return curMax;
}