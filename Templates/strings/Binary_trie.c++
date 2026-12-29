struct Binary_trie
{
    int mx = 30 ;
    struct Node
    {
        Node * ch[2] ;
        ll cnt ;
        
        Node()
        {
            ch[0] = ch[1] = 0 ;
            cnt = 0 ;
        }
    };
    
    Node * root = new Node() ;
    //================================================================//
    void insert ( ll x )
    {
        Node * cur = root ;
        cur -> cnt ++ ;
        for ( int i = mx ; i >= 0 ; i -- )
        {
            bool idx = ( x >> i ) & 1 ;
            if ( cur -> ch[idx] == 0 )
            {
                cur -> ch[idx] = new Node() ;
            }

            cur = cur -> ch[idx] ;
            cur -> cnt ++ ;
        }
    }
    //================================================================//
    void erase ( ll x , int i , Node * cur )
    {
        if ( i == -1 ) 
        {
            cur -> cnt -- ;
            return ;
        }

        bool idx = ( x >> i ) & 1 ;

        erase ( x , i - 1 , cur->ch[idx] ) ;

        cur -> cnt -- ;

        if ( cur -> ch[idx] -> cnt == 0 ) 
        {
            delete cur -> ch[idx] ;
            cur -> ch[idx] = nullptr ;
        }
    }
    //================================================================//
    void erase ( ll x )
    {
        erase ( x , mx , root ) ;
    }
    //================================================================//
    ll mx_xor ( ll x )
    {
        Node * cur = root ;
        ll ret = 0 ;

        for ( int i = mx ; i >= 0 && cur ; i -- )
        {
            bool idx = ( x >> i ) & 1 ;
            if ( cur -> ch[idx^1] )
            {
                cur = cur -> ch[idx^1] ;
                ret |= ( 1LL << i ) ;
            }
            else 
            {
                cur = cur -> ch[idx] ;
            }
        }

        return ret ;
    }
    //================================================================//
    ll mn_xor ( ll x )
    {
        Node * cur = root ;
        ll ret = 0 ;

        for (int i = mx ; i >= 0 && cur ; i--)
        {
            bool idx = (x >> i) & 1 ;
            if (cur->ch[idx])
            {
                cur = cur->ch[idx] ;
            }
            else 
            {
                cur = cur->ch[idx ^ 1] ;
                ret |= (1LL << i) ;
            }
        }

        return ret ;
    }
    //================================================================//
    ll get_mex ()
    {
        Node * cur = root ;
        ll ret = 0 ;

        for ( int i = mx ; i >= 0 ; i -- )
        {
            if ( cur == 0 ) break ;

            if ( cur -> ch[0] && cur -> ch[0] -> cnt == ( 1LL << i ) )
            {
                ret |= ( 1LL << i ) ;
                cur = cur -> ch[1] ;
            }
            else 
            {
                cur = cur -> ch[0] ;
            }
        }

        return ret ;
    }
    //================================================================//
    ll count(ll x) // freq of x
    {
        Node * cur = root ;
        for ( int i = mx ; i >= 0 && cur ; i -- )
        {
            bool idx = (x >> i) & 1 ;
            cur = cur->ch[idx] ;
        }
        return cur ? cur->cnt : 0 ;
    }
    //================================================================//
    ll kth_element(ll k) // kth smallest element
    {
        if (k > root->cnt || k <= 0) return -1; 

        Node * cur = root;
        ll ans = 0;

        for (int i = mx; i >= 0 && cur; i--)
        {
            ll left_cnt = (cur->ch[0] ? cur->ch[0]->cnt : 0);

            if (k <= left_cnt)
            {
                cur = cur->ch[0];
            }
            else
            {
                k -= left_cnt;
                ans |= (1LL << i);
                cur = cur->ch[1];
            }
        }

        return ans;
    }
    //================================================================//
    ll count_xor_less_than(ll x, ll k)  // val ^ x < k
    {
        Node * cur = root;
        ll ans = 0;

        for (int i = mx; i >= 0 && cur; i--)
        {
            bool b_x = (x >> i) & 1;
            bool b_k = (k >> i) & 1;

            if (b_k == 1)
            {
                if (cur->ch[b_x])
                {
                    ans += cur->ch[b_x]->cnt;
                }
                cur = cur->ch[b_x ^ 1];
            }
            else
            {
                cur = cur->ch[b_x];
            }
        }

        return ans;
    }
    //================================================================//
    void clear(Node * cur)
    {
        if (!cur) return ;
        clear(cur->ch[0]) ;
        clear(cur->ch[1]) ;
        delete cur;
    }

    void clear()
    {
        clear(root) ;
        root = new Node() ;
    }
    //================================================================//
 
};