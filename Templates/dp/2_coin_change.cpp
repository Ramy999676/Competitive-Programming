
#include <bits/stdc++.h>
#define ll long long
#define el '\n'
const int OO = 0x3f3f3f3f ;
#define RAMY ios_base::sync_with_stdio(0), cout.tie(0), cin.tie(0);
using namespace std ;
/*==============================================*/
// Look Down :)
const int N = 1000 , M = 1000 ; 
int x , coin[] = { 1 , 5 , 10 , 20 , 50 } ;
// int x , coin[] = { 20 , 10 , 1 , 5 , 50 } ;
int solve1 ( int x , int n )
{
    if ( x == 0 ) return 1 ;
    if ( n == -1 ) return 0 ;

    int op1 = 0 ;
    if ( coin[n] <= x )
    {
        op1 = solve1 ( x - coin[n] , n ) ; 
    }
    int op2 = solve1 ( x , n - 1 ) ; 
    return op1 + op2 ;
}

int mem[N][M] ;
int solve2 ( int x , int n )
{
    if ( x == 0 ) return 1 ;
    if ( n == -1 ) return 0 ;

    if ( mem[x][n] != -1 ) return mem[x][n] ; 
    int op1 = 0 ;
    if ( coin[n] <= x )
    {
        op1 = solve2 ( x - coin[n] , n ) ; 
    }
    int op2 = solve2 ( x , n - 1 ) ; 
    return mem[x][n] = op1 + op2 ;
}

//! ll في مسائل اوجد عدد الطرق لازم تستعمل 
const int n = 5 , max_x = 1e5 + 5 ;
ll dp[n+1][max_x] ;
ll solve3 ()
{
    for ( int i = 0 ; i <= n ; i ++ ) dp[i][0] = 1 ; 
    for ( int i = 1 ; i <= x ; i ++ ) dp[0][i] = 0 ;

    for ( int i = 1 ; i <= n ; i ++ )
    {
        for ( int j = 1 ; j <= x ; j ++ )
        {
            ll op1 = 0 ;
            if ( coin[i-1] <= j )
            {
                op1 = dp[i][ j - coin[i-1] ] ;
            }

            ll op2 = dp[i-1][j] ;

            dp[i][j] = op1 + op2 ;
        }
    }
    
    return dp[n][x] ;
}

ll dp2[2][max_x] ;
ll solve4 ()
{

    //! dp2[0][0] = dp2[1][0] = 1 ;
    for ( int i = 0 ; i <= n ; i ++ ) dp2[ i % 2 ][0] = 1 ;
    for ( int i = 1 ; i <= x ; i ++ ) dp2[0][i] = 0 ;

    for ( int i = 1 ; i <= n ; i ++ )
    {
        for ( int j = 1 ; j <= x ; j ++ )
        {
            ll op1 = 0 ;
            if ( coin[i-1] <= j )
            {
                op1 = dp2[i % 2][ j - coin[i-1] ] ;
            }

            ll op2 = dp2[ (i-1) % 2 ][j] ;

            dp2[ i % 2][j] = op1 + op2 ;
        }
    }
    
    return dp2[n % 2 ][x] ;
}
/*==============================================*/
void Captain()
{
    cin >> x ;
    cout << solve1 ( x , 4 ) << el ;

    memset ( mem , -1 , sizeof mem ) ;
    cout << solve2 ( x , 4 ) << el ;

    cout << solve3 () << el ;

    cout << solve4 () << el ;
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