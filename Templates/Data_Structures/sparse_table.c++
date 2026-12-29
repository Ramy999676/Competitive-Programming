class sparse_table 
{
    private:

    struct node
    {
        ll mn = LLONG_MAX ;
        ll mx = LLONG_MIN ;
        ll sum = 0 ;
        ll g = 0 ;
        ll bit_or  = 0 ;
        ll bit_and = -1 ;
        ll bit_xor = 0 ;

        void apply ( ll val )
        {
            mn = mx = sum = g = bit_or = bit_and = bit_xor = val ;
        }

        void merge ( node L , node R )
        {
            mn = min  ( L.mn , R.mn ) ;
            mx = max  ( L.mx , R.mx ) ;
            g =  gcd  ( L.g , R.g ) ;
            sum =     ( L.sum + R.sum ) ;
            bit_or  = ( L.bit_or | R.bit_or ) ;
            bit_and = ( L.bit_and & R.bit_and ) ;
            bit_xor = ( L.bit_xor ^ R.bit_xor ) ;
        }
    };

    ll sz = 0 ;
    vector < vector < node > > table ;

    void build( vector < ll >& v )
    {
        sz = (ll)v.size() ;

        ll k = __lg(sz) + 1 ;
        table.assign ( sz , vector < node > ( k ) ) ;

        for ( ll i = 0 ; i < sz ; i ++ )
        {
            table[i][0].apply(v[i]) ;
        }

        for ( ll pw = 1 ; ( 1LL << pw ) <= sz ; pw ++ ) 
        {
            for ( ll i = 0 ; i + ( 1LL << pw) <= sz ; i ++ )
            {
                table[i][pw].merge( table[i][pw-1] , table [i + (1<<(pw-1)) ][pw-1] ) ;
            }
        }
    }

    // overlap query O(1)
    node query1 ( ll l , ll r )
    {
        ll len = r - l + 1 ;
        ll pw = __lg(len) ;

        node ans ;
        ans.merge ( table[l][pw] , table[r - ( 1LL << pw ) + 1][pw] ) ;

        return ans ;
    }

    // no overlap query O(log)
    node query2 ( ll l , ll r )
    {
        node ans ;
        bool first = true ;

        while ( l <= r )
        {
            ll len = r - l + 1 ;
            ll pw = __lg(len) ;

            if ( first )
            {
                ans = table[l][pw] ;
                first = false ;
            }
            else
            {
                node cur ;
                cur.merge( ans , table[l][pw] ) ;
                ans = cur ;
            }

            l += (1LL << pw) ;
        }

        return ans ;
    }

public:

    sparse_table( vector < ll >&v ) { build(v) ; } 
    
    ll get_sum ( ll l , ll r ) { return query2 ( l , r ).sum ; }
    ll get_mn  ( ll l , ll r ) { return query1 ( l , r ).mn ; }
    ll get_mx  ( ll l , ll r ) { return query1 ( l , r ).mx ; }
    ll get_g   ( ll l , ll r ) { return query1 ( l , r ).g ; }
    ll get_or  ( ll l , ll r ) { return query1 ( l , r ).bit_or ; }
    ll get_and ( ll l , ll r ) { return query1 ( l , r ).bit_and ; }
    ll get_xor ( ll l , ll r ) { return query2 ( l , r ).bit_xor ; }

    node get_node ( ll l , ll r ) { return query1 ( l , r ) ; }
};