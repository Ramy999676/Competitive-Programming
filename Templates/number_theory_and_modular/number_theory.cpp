vector <ll> divisors ( ll x )  // O (sqrt(N))
{
    vector<ll> answer ;
    for ( ll i = 1 ; i * i <= x ; i ++ )
    {
        if ( x % i == 0 )
        {
            answer.push_back(i) ;
            if( i * i != x  )
            answer.push_back( x / i ) ;
        }
    }
    // sort(all(answer)) ;
    return answer ;
}
/*==============================================*/
vector <ll> prime_factors (ll x) // O (sqrt(N))
{
    vector <ll> answer ;
    
    while ( x % 2 == 0 )
    {
        answer.push_back(2) ;
        x /= 2 ;
    }
    
    for ( ll i = 3 ; i * i <= x  ; i += 2 ) 
    {
        while( x % i == 0)
        {
            answer.push_back(i) ;
            x /= i ;
        }
    }
    if (x > 1) answer.push_back(x) ;
    return answer ;
}
/*==============================================*/
bool is_prime(ll x) // O ( sqrt(n) / 2 ) 
{
    if ( x < 2 ) return false ; 
    if ( x != 2 and x % 2 == 0 ) return false ;
    for ( ll i = 3 ; i * i <= x  ; i += 2 )
    {
        if( x % i == 0)
        {
            return false ;
        }
    }
    return true ;
}
/*==============================================*/
bool isPrime[N] ;
void sieve()
{
    fill( isPrime , isPrime + N , true ) ;
    isPrime[0] = isPrime[1] = false ;
    for( ll i = 2 ; i * i < N ; i ++ )
    {
        if( isPrime[i] )
        {
            for (int j = i * i ; j < N ; j += i )
            {
                isPrime[j] = false ;
            }
        }
    }
}
/*==============================================*/
vector <ll> multi ( ll x , ll n )
{
    vector<ll> answer ;
    for ( ll i = x ; i <= n ; i += x )
    {
        answer.push_back(i) ;
    }
    return answer ;
}
/*==============================================*/
//? sieve O(N) ;
const int N = 1e8;
bitset<N + 1> isPrime ;
vector<int> primes ;

void linear_sieve() {
    isPrime.set();  
    isPrime[0] = isPrime[1] = false;

    for (int i = 2; i <= N; i++) 
    {
        if (isPrime[i]) {
            primes.push_back(i);
        }
        for (int p : primes) {
            if (1LL * i * p > N) break;
            isPrime[i * p] = false;
            if (i % p == 0) break;
        }
    }
}
/*==============================================*/
const int MAX = 1e5 ; 
vector < int > divs[MAX + 1] ;

void generate_divisors ()
{
    for ( int i = 1 ; i <= MAX ; i ++ )
    {
        for ( int j = i ; j <= MAX ; j += i )
        {
            divs[j].push_back(i) ; 
        }
    }
}
/*==============================================*/
//? افضل طريقه لو عايز تجيب البرايم فاكتورز و فيه كويري 
//? O ( N * log ( log (N) ) + N ) + O ( q * log(N)) 
const int N = 1e6 + 5 ;
int spf[N] ; // smallest prime factor

void sieve_spf() 
{

    for ( int i = 1 ; i < N ; i ++ ) spf[i] = i ; 

    for ( int i = 2 ; i * i < N ; i ++ ) 
    {
        if ( spf[i] == i ) 
        { // i is prime
            for ( int j = i * i ; j < N ; j += i ) 
            {
                if ( spf[j] == j )  spf[j] = i ;
            }
        }
    }
}
vector < ll > prime_factors( ll x )
{
    vector < ll > ans ;
    while ( x != 1 )
    {
        ans.push_back( spf[x] ) ;
        x /= spf[x] ; 
    }
    
    return ans ;
}
int main() {

    sieve_spf() ;

    int q;
    cin >> q;
    while (q--) {
        int n;
        cin >> n;
        while (n > 1)
        {
            cout << spf[n] << " " ;
            n /= spf[n] ;
        }
        cout << "\n" ;
    }

    return 0 ;
}
/*==============================================*/
// number of divisors
// O( sq(n) / 9699690 )
ll numberOfDivisors ( ll n )
{
    int primes[] = { 2 , 3 , 5 , 7 , 11 , 13 , 17 , 19 } ;
    ll num = 1 , ans = 1 ;
    for ( int it : primes )
    {
        int c = 0 ;
        while( n % it == 0 )
        {
            n /= it ;
            c ++ ;
        }
        ans *= c + 1 ;
        num *= it ;
    }

    int all = 0 ;
    for ( int i = 1 ; i < num ; i ++ )
    {
        bool can = 1 ;
        for ( int it : primes )
        {
            if( i % it == 0 )
            {
                can = 0 ;
            }
        }

        if(can)
        {
            ll j = i ;
            for ( ; j * j < n ; j += num )
            {
                if( n % j == 0 )
                {
                    all += 2 ;
                }
            }
            if ( j * j == n )
            {
                all ++ ;
            }
        }
    }
    return ans * all ;
}
/*==============================================*/
bool is_perfect_square(ll x)
{
    ll y = (ll)sqrtl(x) ;
    while(y * y < x) y ++ ;
    while(y * y > x) y -- ;
    return x == y * y ;
}
/*==============================================*/
//! is_prime -> 1e18 // O( 5 * log(N) ) 
#include <iostream>
#include <random>

using namespace std;
typedef unsigned long long ull ;

ull mulmod(ull a, ull b, ull m) {
    return (ull)((__int128)a * b % m);
}

ull power(ull base, ull exp, ull mod) {
    ull res = 1;
    base %= mod;
    while (exp > 0) {
        if (exp % 2 == 1) res = mulmod(res, base, mod);
        base = mulmod(base, base, mod);
        exp /= 2;
    }
    return res;
}

bool is_prime(ull n, int k = 5) 
{
    if (n < 2) return false;
    if (n == 2 || n == 3) return true;
    if (n % 2 == 0) return false;

    ull d = n - 1;
    int s = 0;
    while (d % 2 == 0) {
        d /= 2;
        s++;
    }

    static mt19937_64 rng(1337); 
    
    for (int i = 0; i < k; i++) {
        ull a = 2 + rng() % (n - 4);
        ull x = power(a, d, n);

        if (x == 1 || x == n - 1) continue;

        bool composite = true;
        for (int r = 1; r < s; r++) {
            x = mulmod(x, x, n);
            if (x == n - 1) {
                composite = false;
                break;
            }
        }
        if (composite) return false;
    }
    return true;
}