#include <iostream>

using namespace std;

int isPrime(int n);
int isPanoramix(int n,int m);
int main(){
    int n, m;
    cin >> n >> m;
    cout << (isPanoramix(n,m) ? "YES" : "NO");
    return 0;
}

int isPrime(int n){
    if (n== 2) return 1;
    
    if (n == 1 || n%2 == 0) return 0;
    int isPrime = 1;
    for (size_t i = 3; i < n/2; i+=2)
    {
        if (n % i == 0){
            isPrime = 0;
            break;
        }
    }
    return isPrime;
}

int isPanoramix(int n , int m){
    if ( !( isPrime(n) && isPrime(m)) || n == m) return 0;
    if (m < n ) return isPanoramix(m,n);

    int isPanoramix = 1;
    for (size_t i = n+1 ; i < m; i++)
    {
        if (isPrime(i))
        {
            isPanoramix = 0;
            break;
        }
    }
    return isPanoramix;
}