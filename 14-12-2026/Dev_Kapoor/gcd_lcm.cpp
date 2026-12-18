#include <iostream>
#include <numeric>
#include <random>
#include <vector>

using namespace std;

void createSet(int sum,vector<int> *ptr);

int main()
{
    int inp;
    cin >> inp;

    vector<int> rn = {0,0,0,0};
    vector<int> *ptr = &rn;
    createSet(inp,ptr);
    while (gcd(rn[0],rn[1]) != lcm(rn[2],rn[3]))
    {
        createSet(inp,ptr);
    }

    cout << rn[0] << " " << rn[1] << " " << rn[2] << " " << rn[3];
    return 0;
}

void createSet(int sum,vector<int> *ptr)
{

    random_device rd;
    default_random_engine gen(rd());

    int a = uniform_int_distribution<int>(1, sum - 3)(gen);
    int b = uniform_int_distribution<int>(1, sum - a - 2)(gen);
    int c = uniform_int_distribution<int>(1, sum - a - b - 1)(gen);
    int d = sum - a - b - c;

    (*ptr)[0] = a;(*ptr)[1] = b;(*ptr)[2] = c;(*ptr)[3] = d;
}