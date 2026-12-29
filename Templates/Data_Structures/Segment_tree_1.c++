class segment_tree
{
private:

    struct node
    {
        ll mx = 0 ;
        void apply ( ll lx , ll rx , ll val ) 
        {
            mx = val ;
        }

        void merge ( node L , node R )
        {
            mx = max( L.mx , R.mx ) ;
        }
    }; 

    ll sz = 1 ;
    vector < node > seg ;

    void build ( ll x , ll lx , ll rx , vector <ll>& v )
    {
        if ( lx == rx )
        {
            if ( lx < (ll)v.size() )
            {
                seg[x].apply( lx , rx , v[lx] ) ;
            }
            return ;
        }

        ll left_child = ( (2 * x) + 1 ) ; 
        ll right_child = ( (2 * x) + 2 ) ; 
        ll mid = ( lx + rx ) / 2 ;

        build( left_child , lx , mid , v ) ;
        build( right_child , mid + 1 , rx , v ) ;

        seg[x].merge (seg[left_child] , seg[right_child] ) ;
    }

    void update ( ll x , ll lx , ll rx , ll idx , ll val ) 
    {
        if ( lx == rx )
        {
            seg[x].apply( lx , rx , val ) ;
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

        seg[x].merge( seg[left_child] , seg[right_child] ) ;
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

    //! needs max
    //! 0 index
    // ll find_first ( ll x , ll lx , ll rx , ll l , ll r , ll val )
    // {
    //     if ( rx < l || lx > r ) return -1 ;
    //     //! lower
    //     if ( seg[x].mx < val ) return -1 ;
    //     //! upper
        // if ( seg[x].mx <= val ) return -1 ;
    //     if ( lx == rx ) return lx ;
    //     ll left_child = (2 * x) + 1 ;
    //     ll right_child = (2 * x) + 2 ;
    //     ll mid = (lx + rx) / 2 ;
    //     ll res = find_first( left_child , lx , mid , l , r , val ) ;
    //     if ( res != -1 ) return res ;
    //     return find_first( right_child , mid + 1 , rx , l , r , val ) ;
    // }

public:

    segment_tree( vector <ll>& v )
    {
        while ( sz < (ll)v.size() )
        {
            sz *= 2 ;
        }
        
        seg.assign( 2 * sz , node() ) ;

        build ( 0 , 0 , sz - 1 , v ) ;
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
    // ll find_first( ll l , ll r , ll val )
    // {
    //     if ( l > r ) return -1 ;
    //     return find_first( 0 , 0 , sz - 1 , l , r , val ) ;
    // }
};