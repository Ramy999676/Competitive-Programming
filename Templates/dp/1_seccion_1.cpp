
#include <bits/stdc++.h>
#define ll long long
#define el '\n'
const int OO = 0x3f3f3f3f ;
#define RAMY ios_base::sync_with_stdio(0), cout.tie(0), cin.tie(0);
using namespace std ;
/*==============================================*/
// Look Down :)
const int N = 1000 , M = 1000 ; 
int n = 5 , maxW = 10 ,
w[] = { 5 , 7 , 2 , 5 , 3 } , 
p[] = { 10 , 7 , 10 , 12 , 6 } ; 

int solve1 ( int n , int rem )
{
    if ( n == 0 || rem == 0 ) 
    return 0 ; 

    int op1 = -OO ; 
    if ( w[n-1] <= rem )
    {
        op1 = p[n-1] + solve1 ( n - 1 , rem - w[n-1] ) ;
    }

    int op2 = solve1 ( n - 1 , rem ) ;
    return max ( op1 , op2 ) ;  
}

int mem[N][M] ;
int solve2 ( int n , int rem )
{
    if ( n == 0 || rem == 0 ) return 0 ; 

    if ( mem[n][rem] != -1 ) return mem[n][rem] ;

    int op1 = -OO ; 
    if ( w[n-1] <= rem )
    {
        op1 = p[n-1] + solve1 ( n - 1 , rem - w[n-1] ) ;
    }

    int op2 = solve1 ( n - 1 , rem ) ;

    return mem[n][rem] = max (op1 , op2 ) ;
}

int dp[N][M] ; 
int solve3 ( int n , int rem )
{
    //if ( n == 0 || rem == 0 ) return 0 ; 
    // equal : 
    for ( int i = 0 ; i <= n ; i ++ ) dp[0][i] = 0 ;
    for ( int i = 0 ; i <= n ; i ++ ) dp[i][0] = 0 ; 

    for ( int i = 1 ; i <= n ; i ++ )
    {
        for ( int j = 1 ; j <= rem ; j ++ )
        {
            int op1 = -OO ; 
            if ( w[i] <= j )
            {
                op1 = p[i] + dp[i-1][ j - w[i] ]  ;
            }

            int op2 = dp[i-1][j] ; 

            dp[i][j] = max ( op1 , op2 ) ;
        }
    }

    return dp[n][rem] ;
}

int dp2[2][M] ;
int solve4 ( int n , int rem )
{
    //if ( n == 0 || rem == 0 ) return 0 ; 
    // equal : 
    for ( int i = 0 ; i <= n ; i ++ ) dp2[0][i] = 0 ;
    dp2[0][0] = dp[1][0] = 0 ; 

    for ( int i = 1 ; i <= n ; i ++ )
    {
        for ( int j = 1 ; j <= rem ; j ++ )
        {
            // % 2 = & 1 
            int op1 = -OO ; 
            if ( w[i] <= j )
            {
                op1 = p[i] + dp2[ (i-1) % 2 ][ j - w[i] ]  ;
            }
            int op2 = dp2[ (i-1) % 2 ][j] ; 
            dp2[ (i % 2 ) ][j] = max ( op1 , op2 ) ;
        }
    }

    return dp2[ (n) % 2 ][rem] ;
}
/*==============================================*/
void Captain()
{
    cout << solve1 ( n , maxW ) << el ; 
    memset ( mem , -1 , sizeof mem ) ;
    cout << solve2 ( n , maxW ) << el  ; 

    cout << solve3 ( n , maxW ) << el ;

    cout << solve4 ( n , maxW ) << el ;

} 
/*==============================================*/
int main() 
{
    RAMY 
    // freopen("input.txt","r",stdin);
    // freopen("output.txt","w",stdout);
    ll test = 1 ;
    // cin >> test ;
    
    while ( test -- )
    { Captain() ; }

    return 0 ;
}