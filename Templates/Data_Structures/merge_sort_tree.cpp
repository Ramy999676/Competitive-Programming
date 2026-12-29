//! how many elements greater than K in range  
//! without update
class segment_tree
{
private:

    struct node
    {
        vector < ll > vv ;
        void apply ( ll lx , ll rx , ll val ) 
        {
            vv = {val} ;
        }

        void merge ( node L , node R )
        {
            auto & a = L.vv ;
            auto & b = R.vv ; 

            ll i = 0 , j = 0 ; 

            while ( i < a.size() && j < b.size() )
            {
                if ( a[i] <= b[j] )
                vv.push_back(a[i++]) ;
                else
                vv.push_back(b[j++]) ;
            }
            
            vv.insert( vv.end() , a.begin() + i , a.end() ) ; 
            vv.insert( vv.end() , b.begin() + j , b.end() ) ;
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

        seg[x].merge ( seg[left_child] , seg[right_child] ) ;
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

    ll query ( ll x , ll lx , ll rx , ll l , ll r , ll val )
    {
        if ( lx >= l && rx <= r ) 
        {
            auto & vec = seg[x].vv ;
            return vec.size() - (upper_bound(all(vec) , val ) - vec.begin() ) ;
        }

        if ( lx > r || rx < l ) return 0 ;

        ll left_child = ( (2 * x) + 1 ) ; 
        ll right_child = ( (2 * x) + 2 ) ; 
        ll mid = ( lx + rx ) / 2 ;

        ll L = query ( left_child , lx , mid , l , r , val ) ;
        ll R = query ( right_child , mid + 1 , rx , l , r , val ) ;

        ll ans ;
        return L + R ;
    }

public:

    segment_tree( vector <ll>& v )
    {
        while ( sz < (ll)v.size() )
        {
            sz *= 2 ;
        }
        
        seg.assign( 2* sz , node() ) ;

        build ( 0 , 0 , sz - 1 , v ) ;
    };

    void update ( ll idx , ll val )
    {
        update ( 0 , 0 , sz - 1 , idx , val ) ;
    }
    ll query ( ll l , ll r , ll val )
    {
        return query ( 0 , 0 , sz - 1 , l , r , val ) ;
    }
};