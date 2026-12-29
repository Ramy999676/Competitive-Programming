/*==============================================*/
//! 2D Partial Sum (Difference Array)
/*==============================================*/
// 1-indexed: (1..n , 1..m)
struct Partial2D
{
    int n , m ;
    vector < vector < ll > > g ;

    Partial2D () {}
    Partial2D ( int _n , int _m )
    {
        init ( _n , _m ) ;
    }

    void init ( int _n , int _m )
    {
        n = _n ;
        m = _m ;
        g.assign ( n + 2 , vector < ll > ( m + 2 , 0 ) ) ;
    }

    // add val to rectangle (x1, y1) .. (x2, y2) in O(1)
    void add ( int x1 , int y1 , int x2 , int y2 , ll val = 1 )
    {
        if ( x1 > x2 || y1 > y2 ) return ;
        g[x1][y1] += val ;
        g[x1][y2 + 1] -= val ;
        g[x2 + 1][y1] -= val ;
        g[x2 + 1][y2 + 1] += val ;
    }

    // build once after all add() -> g[i][j] holds final value of cell (i, j)
    void build ()
    {
        for ( int i = 1 ; i <= n ; i ++ )
        {
            for ( int j = 1 ; j <= m ; j ++ )
            {
                g[i][j] += g[i - 1][j] + g[i][j - 1] - g[i - 1][j - 1] ;
            }
        }
    }

    // value at cell (x, y) after build()
    ll get ( int x , int y )
    {
        return g[x][y] ;
    }

    // sum of rectangle (x1, y1) .. (x2, y2) after build_prefix()
    ll query ( int x1 , int y1 , int x2 , int y2 )
    {
        if ( x1 > x2 || y1 > y2 ) return 0 ;
        return g[x2][y2] - g[x1 - 1][y2] - g[x2][y1 - 1] + g[x1 - 1][y1 - 1] ;
    }
};
/*==============================================*/
//! 2D Prefix Sum (Static Grid Queries)
/*==============================================*/
// 1-indexed: (1..n , 1..m)
struct Prefix2D
{
    int n , m ;
    vector < vector < ll > > pref ;

    Prefix2D () {}
    Prefix2D ( int _n , int _m )
    {
        init ( _n , _m ) ;
    }

    void init ( int _n , int _m )
    {
        n = _n ;
        m = _m ;
        pref.assign ( n + 2 , vector < ll > ( m + 2 , 0 ) ) ;
    }

    // set initial value at cell (x, y) before build()
    void set ( int x , int y , ll val )
    {
        pref[x][y] = val ;
    }

    void build ()
    {
        for ( int i = 1 ; i <= n ; i ++ )
        {
            for ( int j = 1 ; j <= m ; j ++ )
            {
                pref[i][j] += pref[i - 1][j] + pref[i][j - 1] - pref[i - 1][j - 1] ;
            }
        }
    }

    // sum of rectangle (x1, y1) .. (x2, y2) in O(1)
    ll query ( int x1 , int y1 , int x2 , int y2 )
    {
        if ( x1 > x2 || y1 > y2 ) return 0 ;
        return pref[x2][y2] - pref[x1 - 1][y2] - pref[x2][y1 - 1] + pref[x1 - 1][y1 - 1] ;
    }
};
/*==============================================*/
