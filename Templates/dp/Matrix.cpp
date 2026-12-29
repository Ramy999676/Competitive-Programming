using Row = vector < ll > ;
using Matrix = vector < Row > ;

Matrix mul ( Matrix & a , Matrix & b )
{
    int n = a.size() , m = a[0].size() , k = b[0].size() ;
    Matrix res ( n , Row(k) ) ; // mul 
    // Matrix res ( n , Row(k , INF) ) ; // mn 

    for ( int i = 0 ; i < n ; i ++ )
    {
        for ( int j = 0 ; j < k ; j ++ )
        {
            for ( int o = 0 ; o < m ; o ++ )
            {
                // --- mul ---
                res[i][j] += 1LL * a[i][o] * b[o][j] % mod ;
                res[i][j] += mod ;
                res[i][j] %= mod ;

                // --- mn ---
                // if ( a[i][o] == INF || b[o][j] == INF ) continue ;
                // res[i][j] = min ( res[i][j] , a[i][o] + b[o][j] ) ;
            }
        }
    }

    return res ;
}

Matrix power ( Matrix a , ll b )
{
    int n = a.size() ;
    Matrix res ( n , Row(n) ) ; // mul
    // Matrix res ( n , Row ( n , INF ) ) ; // mn

    for ( int i = 0 ; i < n ; i ++ ) res[i][i] = 1 ; // mul
    // for ( int i = 0 ; i < n ; i ++ ) res[i][i] = 0 ; // mn , mx

    while (b)
    {
        if ( b & 1 ) res = mul ( res , a ) ;

        a = mul ( a , a ) ;
        b >>= 1 ;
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
    ll n ; cin >> n ;

    Matrix S = {{ 0 , 0 , 0 , 0 , 0 , 1 }} ;
    Matrix T ( 6 , Row(6) ) ;
    // = {
    //     { 0 , 1 , 0 , 0 , 0 , 0 } ,
    //     { 0 , 0 , 1 , 0 , 0 , 0 } ,
    //     { 0 , 0 , 0 , 1 , 0 , 0 } , 
    //     { 0 , 0 , 0 , 0 , 1 , 0 } , 
    //     { 0 , 0 , 0 , 0 , 0 , 1 } , 
    //     { 1 , 1 , 1 , 1 , 1 , 1 }
    // } ;

    for ( int i = 0 ; i < 5 ; i ++ )
    T[i][i+1] = 1 ;
    for ( int i = 0 ; i < 6 ; i ++ )
    T[5][i] = 1 ;

    T = power ( T , n ) ;
    S = mul ( S , T ) ;

    cout << S[0][5] << el ;
}
/*==============================================*/
void Captain()
{
    ll n , m , q ; cin >> n >> m >> q ;
    
    Matrix T( n , Row ( n , 0 ) ) ;

    for ( int i = 0 ; i < m ; i ++ )
    {
        ll u , v ; cin >> u >> v ;
        T[--u][--v] = 1 ;
    }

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

        for ( int i = 0 ; i < 30 ; i ++ )
        {
            if ( ( k >> i ) & 1 ) 
            S = mul( S , P[i] ) ;
        }

        cout << S[0][v] << el ;
    }
}
/*==============================================*/
using Row = vector < ll > ;
using Matrix = vector < Row > ;
Matrix mul ( Matrix & a , Matrix & b )
{
    int n = a.size() , m = a[0].size() , k = b[0].size() ;
    Matrix res ( n , Row(k , INF ) ) ;

    for ( int i = 0 ; i < n ; i ++ )
    {
        for ( int j = 0 ; j < k ; j ++ )
        {
            for ( int o = 0 ; o < m ; o ++ )
            {
                if ( a[i][o] < INF && b[o][j] < INF )//
                {
                    res[i][j] = min ( res[i][j] , a[i][o] + b[o][j] ) ;
                }
            }
        }
    }

    return res ;
}

Matrix power ( Matrix a , ll b )
{
    int n = a.size() ;
    Matrix res ( n , Row(n , INF) ) ;//

    for ( int i = 0 ; i < n ; i ++ ) res[i][i] = 0 ;//

    while (b)
    {
        if ( b & 1 )
        res = mul ( res , a ) ;
        a = mul ( a , a ) ;
        b >>= 1 ;
    }

    return res ;
}
/*==============================================*/
void Captain()
{
    ll n , m , k ; cin >> n >> m >> k ;
    
    Matrix T( n , Row ( n , INF ) ) ;//

    for ( int i = 0 ; i < m ; i ++ )
    {
        ll u , v , w ; cin >> u >> v >> w ;
        u -- , v -- ;
        T[u][v] = min ( T[u][v] , w ) ;
    }
    // return ;
    T = power ( T , k ) ;

    ll ans = INF ;
    
    for ( int i = 0 ; i < n ; i ++ )
    {
        for ( int j = 0 ; j < n ; j ++ )
        {
            ans = min ( ans , T[i][j] ) ;
        }
    }

    if ( ans >= INF / 2 ) 
    cout << "IMPOSSIBLE" << el ;
    else 
    cout << ans << el ;
}