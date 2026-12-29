ll fast_power ( ll a , ll b )
{
    if (!b) return 1 ;

    ll p = fast_power( a , b / 2 ) ;
    ll ans = ( p * p ) ;

    if ( b & 1 ) ans *= a ;

    return ans ;
}

ll fast_power_mod ( ll a , ll b )
{
    ll res = 1 ;
    a %= mod ;
    while ( b ) 
    {
        if ( b & 1 ) res = ( res * a ) % mod ;
        a = ( a * a ) % mod ;
        b >>= 1 ;
    }
    return res ;
}

ll add(ll n, ll r)
{
    return ((n % mod) + (r % mod)) % mod ;
}

ll sub(ll n, ll r)
{
    return ((n % mod) - (r % mod) + mod) % mod ;
}

ll mul(ll n, ll r)
{
    return (n % mod) * (r % mod) % mod ;
}

ll inv ( ll n )
{
    return fast_power_mod(n, mod - 2) % mod ;
}

ll divi(ll n, ll r)
{
    return (n % mod * inv(r)) % mod ;
}

ll fact[N] , invfact[N] ;
void factorial ()
{
    fact[0] = fact[1] = 1 ;
    invfact[0] = 1 ;
    invfact[1] = inv(1) ;
    for ( int i = 2 ; i < N ; i ++ )
    {
        fact[i] = mul( i , fact[i-1] ) ;
        invfact[i] = mul ( inv(i) , invfact[i-1] ) ;
    }
}

ll ncr ( ll n , ll r )
{
    if ( r < 0 || r > n ) return 0 ;
    return mul ( mul ( fact[n] , invfact[r] ) , invfact[n-r] ) ;
}
int inv_num[2*M] ;
void pree ()
{
    inv_num[1] = 1 ;
    for ( int i = 2 ; i < 2*M ; i ++ )
    {
        inv_num[i] = (1LL * (mod - mod / i) * inv_num[mod % i]) % mod ;
    }
}

ll npr ( ll n , ll r )
{
    if ( r < 0 || r > n ) return 0 ;
    return mul ( fact[n] , invfact[n-r] ) ;
}

ll catalan( ll n )
{
    return ( mul ( ncr ( 2 * n , n ) , divi( 1 , n + 1 ) ) ) ;
}
