const ll b1 = 127 , b2 = 131 ;
const ll mod1 = 1e9 + 7 , mod2 = 1e9 + 9 ;
vector < ll > pw1(N) , pw2(N) ;

void init()
{
    pw1[0] = pw2[0] = 1 ;
    for ( int i = 1 ; i < N ; i ++ )
    {
        pw1[i] = 1LL * pw1[i-1] * b1 % mod1 ;
        pw2[i] = 1LL * pw2[i-1] * b2 % mod2 ;
    }
}

class segment_tree 
{
private:
    struct node
    {
        ll h1 = 0 , h2 = 0 ;
        ll len = 0 ;

        void apply ( ll lx , ll rx , ll val )
        {
            h1 = val % mod1 ;
            h2 = val % mod2 ;
            len = 1 ;
        }

        void merge ( node L , node R )
        {
            len = L.len + R.len ;
            h1 = ( ( L.h1 * pw1[R.len] ) % mod1 + R.h1 ) % mod1 ;
            h2 = ( ( L.h2 * pw2[R.len] ) % mod2 + R.h2 ) % mod2 ;
        }
    };

    ll sz = 1 ;
    vector < node > seg ;

    void build ( ll x , ll lx , ll rx , string &s )
    {
        if ( lx == rx )
        {
            if ( lx < (ll)s.size() )
            {
                seg[x].apply ( lx , rx , s[lx] - 'a' + 1 ) ;
            }
            return ;
        }

        ll left_child = ( (2 * x) + 1 ) ; 
        ll right_child = ( (2 * x) + 2 ) ; 
        ll mid = ( lx + rx ) / 2 ;

        build ( left_child , lx , mid , s ) ;
        build ( right_child , mid + 1 , rx , s ) ;

        seg[x].merge ( seg[left_child] , seg[right_child] ) ;
    }

    void update ( ll x , ll lx , ll rx , ll idx , ll val ) 
    {
        if ( lx == rx ) 
        {
            seg[x].apply ( lx , rx , val ) ; 
            return ;
        }

        ll left_child = ( (2 * x) + 1 ) ; 
        ll right_child = ( (2 * x) + 2 ) ; 
        ll mid = ( lx + rx ) / 2 ;

        if ( idx <= mid )
        {
            update ( left_child , lx , mid , idx , val ) ;
        }
        else 
        {
            update ( right_child , mid + 1 , rx , idx , val ) ;
        }

        seg[x].merge ( seg[left_child] , seg[right_child] ) ;
    }
    
    node query ( ll x , ll lx , ll rx , ll l , ll r )
    {
        if ( lx >= l && rx <= r ) return seg[x] ;
        if ( lx > r || rx < l ) return node() ;

        ll left_child = ( (2 * x) + 1 ) ; 
        ll right_child = ( (2 * x) + 2 ) ; 
        ll mid = ( lx + rx ) / 2 ;

        node L = query ( left_child , lx , mid , l , r ) ;
        node R = query ( right_child , mid + 1 , rx , l , r ) ;

        node ans ;
        ans.merge ( L , R ) ;
        return ans ;
    }

public:

    segment_tree( string & s )
    {
        while ( sz < (ll)s.size() )
        {
            sz *= 2 ;
        }

        seg.assign( 2 * sz , node() ) ;

        build ( 0 , 0 , sz - 1 , s ) ;
    };

    segment_tree( ll n )
    {
        while ( sz < n )
        {
            sz *= 2 ;
        }

        seg.assign( 2 * sz , node() ) ;
    }
    void update ( ll idx , ll val )
    {
        update ( 0 , 0 , sz - 1 , idx , val ) ;
    }
    node query( ll l , ll r )
    {
        return query ( 0 , 0 , sz - 1 , l , r ) ;
    }
};