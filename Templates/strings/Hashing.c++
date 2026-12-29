const ll mod1 = 1e9 + 7 , mod2 = 2e9 + 11 ;
const ll b1 = 127 , b2 = 131 ;
ll pw1[N] , pw2[N] , inv1 , inv2 ;

ll power ( ll a , ll b , ll m ) 
{
    ll res = 1 ;
    a %= m ;
    while ( b ) 
    {
        if ( b & 1 ) res = ( res * a ) % m ;
        a = ( a * a ) % m ;
        b >>= 1 ;
    }
    return res ;
}

void init() 
{
    pw1[0] = pw2[0] = 1 ; 
    for ( int i = 1 ; i < N ; i ++ )
    {
        pw1[i] = ( pw1[i-1] * b1 ) % mod1 ;
        pw2[i] = ( pw2[i-1] * b2 ) % mod2 ;
    }
    inv1 = power ( b1 , mod1 - 2 , mod1 ) ;
    inv2 = power ( b2 , mod2 - 2 , mod2 ) ;
}

struct Hashing
{
    ll h1 , h2 , len ;
    deque < char > dq ;

    Hashing() { h1 = h2 = len = 0 ; }

    void push_back ( char ch ) 
    {
        int digit = ch - 'a' + 1 ; 

        h1 = ( ( h1 * b1 ) % mod1 + digit ) % mod1 ;
        h2 = ( ( h2 * b2 ) % mod2 + digit ) % mod2 ;
        len ++ ; 
        dq.push_back(ch) ;
    }

    void push_front ( char ch ) 
    {
        int digit = ch - 'a' + 1 ;

        h1 = ( h1 + ( digit * pw1[len] ) % mod1 ) % mod1 ;
        h2 = ( h2 + ( digit * pw2[len] ) % mod2 ) % mod2 ;
        len ++ ; 
        dq.push_front(ch) ;
    }

    void pop_back ( char ch = 'a' )
    {
        if ( len == 0 ) return ;

        ch = dq.back() ;
        int digit = ch - 'a' + 1 ;
        dq.pop_back() ;

        h1 = ( ( h1 - digit ) % mod1 + mod1 ) % mod1 ;
        h1 = ( h1 * inv1 ) % mod1 ;
        h2 = ( ( h2 - digit ) % mod2 + mod2 ) % mod2 ;
        h2 = ( h2 * inv2 ) % mod2 ;
        len -- ;
    }

    void pop_front ( char ch = 'a' )
    {
        if ( len == 0 ) return ;

        ch = dq.front() ;
        int digit = ch - 'a' + 1 ;
        dq.pop_front() ;

        len -- ;
        h1 = ( h1 - ( digit * pw1[len] ) % mod1 + mod1 ) % mod1 ;
        h2 = ( h2 - ( digit * pw2[len] ) % mod2 + mod2 ) % mod2 ;
    }

    void clear()
    {
        h1 = h2 = len = 0 ;
        dq.clear() ;
    }

    pair < ll , ll > GetHash() const
    {
        return { h1 , h2 } ;
    }

    bool operator == ( const Hashing & other ) const
    {
        return h1 == other.h1 && h2 == other.h2 ;
    }

};