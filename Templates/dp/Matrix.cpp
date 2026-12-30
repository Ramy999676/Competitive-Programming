using Row = vector < ll > ;
using Matrix = vector < Row > ;

Matrix mul ( const Matrix & a , const Matrix & b )
{
    int n = a.size() , m = a[0].size() , k = b[0].size() ;
    Matrix res ( n , Row(k) ) ; // mul
    // Matrix res ( n , Row(k , INF) ) ; // mn

    // --- mul only if max or min comment this part ---
    const Matrix * B_ptr = &b ;
    Matrix b_norm ;
    for ( int o = 0 ; o < m && B_ptr == &b ; o ++ )
    {
        for ( int j = 0 ; j < k ; j ++ )
        {
            if ( b[o][j] < 0 || b[o][j] >= mod )
            {
                b_norm = b ;
                B_ptr = &b_norm ;
                break ;
            }
        }
    }
    if ( B_ptr != &b )
    {
        for ( int o = 0 ; o < m ; o ++ )
            for ( int j = 0 ; j < k ; j ++ )
                if ( b_norm[o][j] < 0 || b_norm[o][j] >= mod )
                    b_norm[o][j] = ( b_norm[o][j] % mod + mod ) % mod ;
    }
    const Matrix & B = *B_ptr ;
    // -----------------------------------------------

    for ( int i = 0 ; i < n ; i ++ )
    {
        Row & r = res[i] ;
        for ( int o = 0 ; o < m ; o ++ )
        {
            // --- mul ---
            ll val = a[i][o] ;
            if ( val < 0 || val >= mod ) val = ( val % mod + mod ) % mod ;
            if ( !val ) continue ;
            const Row & bo = B[o] ;
            for ( int j = 0 ; j < k ; j ++ )
            {
                r[j] += 1LL * val * bo[j] % mod ;
                if ( r[j] >= mod ) r[j] -= mod ;
            }

            // --- mn ---
            // ll val = a[i][o] ;
            // if ( val == INF ) continue ;
            // const Row & bo = b[o] ;
            // for ( int j = 0 ; j < k ; j ++ )
            // {
            //     if ( bo[j] == INF ) continue ;
            //     if ( val + bo[j] < r[j] ) r[j] = val + bo[j] ;
            // }
        }
    }

    return res ;
}

Matrix power ( Matrix a , ll b )
{
    int n = a.size() ;
    if ( !b )
    {
        Matrix res ( n , Row(n) ) ; // mul
        // Matrix res ( n , Row ( n , INF ) ) ; // mn

        for ( int i = 0 ; i < n ; i ++ ) res[i][i] = 1 ; // mul
        // for ( int i = 0 ; i < n ; i ++ ) res[i][i] = 0 ; // mn , mx
        return res ;
    }

    Matrix res ;
    bool first = true ;

    while ( b )
    {
        if ( b & 1 )
        {
            if ( first ) res = a , first = false ;
            else res = mul ( res , a ) ;
        }

        b >>= 1 ;
        if ( b ) a = mul ( a , a ) ;
    }

    return res ;
}

Matrix calc ( Matrix S , Matrix T , ll k )
{
    T = power ( T , k ) ;

    return mul ( S , T ) ;
}
/*==============================================*/
void Captain()
{
    // log(k) * (n^3 + q * n^2) )
    ll n , m , q ; cin >> n >> m >> q ;
    
    Matrix T( n , Row ( n , 0 ) ) ;

    for ( int i = 0 ; i < m ; i ++ )
    {
        ll u , v ; cin >> u >> v ;
        T[--u][--v] = 1 ;
    }

    // log(k) * n^3 
    vector < Matrix > P(32) ;
    P[0] = T ;
    for ( int i = 1 ; i < 30 ; i ++ )
    {
        P[i] = mul ( P[i-1] , P[i-1] ) ;
    }

    while ( q -- )
    {
        ll u , v , k ; 
        cin >> u >> v >> k ;
        -- u , -- v ;

        Matrix S( 1 , Row ( n , 0 ) ) ;
        S[0][u] = 1 ;

        // log(k) * n^2
        for ( int i = 0 ; i < 30 ; i ++ )
        {
            if ( ( k >> i ) & 1 ) 
            S = mul( S , P[i] ) ;
        }

        cout << S[0][v] << el ;
    }
}
