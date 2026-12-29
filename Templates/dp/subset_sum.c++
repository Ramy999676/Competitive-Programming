//! 1 - good -> all subset sum you can create with the array
//! 2 -> is better
    ll n ; cin >> n ;

    vector < ll > v(n) ;
    for ( auto& it : v ) cin >> it , mx_sum += it ;

    vector < ll > cnt ( mx_sum + 1 ) ;
    for ( auto it : v ) cnt[it] ++ ;

    vector < char > dp ( mx_sum + 1 , 0 ) ;
    dp[0] = 1 ;

    for ( int val = 1 ; val <= mx_sum ; val ++ ) 
    {
        if ( cnt[val] == 0 ) continue ;

        for ( int r = 0 ; r < val ; r ++ ) 
        {
            deque < ll > dq ;
            for ( int k = 0 , sum = r ; sum <= mx_sum ; k ++ , sum += val ) 
            {
                if (dp[sum]) dq.push_back(k) ;

                while ( !dq.empty() && dq.front() < k - cnt[val] )
                dq.pop_front() ;

                dp[sum] = !dq.empty() ;
            }
        }
    }

    for ( int sum = 0 ; sum <= mx_sum ; sum ++ )
    if (dp[sum]) cout << sum << " " ;
//!====================================================================
//!  minumum element needed to create all subset sum
    ll n ; cin >> n ;

    vector < ll > v(n) ;
    for ( auto& it : v ) cin >> it , mx_sum += it ;

    vector < ll > cnt ( mx_sum + 1 ) ;
    for ( auto it : v ) cnt[it] ++ ;

    vector < int > dp ( mx_sum + 1 , 1e9 ) ;
    dp[0] = 0 ;

    for ( int val = 1 ; val <= mx_sum ; val ++ ) 
    {
        if ( cnt[val] == 0 ) continue ;

        for ( int r = 0 ; r < val ; r ++ ) 
        {
            deque < pair < ll , ll > > dq ;
            for ( int k = 0 , sum = r ; sum <= mx_sum ; k ++ , sum += val ) 
            {
                ll x = dp[sum] - k ;

                while ( !dq.empty() && dq.back().first >= x )
                dq.pop_back() ;

                dq.push_back({ x , k }) ;

                while ( !dq.empty() && dq.front().second < k - cnt[val] )
                dq.pop_front() ;

                dp[sum] = dq.front().first + k ;
            }
        }
    }

    for ( int sum = 0 ; sum <= mx_sum ; sum ++ )
    if (dp[sum] != 1e9)
    cout << "sum = " << sum << ", min elements = " << dp[sum] << el ;
    //!====================================================================
    //! 2 - better -> all subset sum you can create with array
    const int MAX = 10005 ;  // max sum

    ll n , k ; 
    cin >> n >> k ;
    vector < ll > v(n + 1) , cnt(n + 1) ;  

    for ( int i = 1 ; i <= n ; i ++ ) cin >> v[i] ;
    for ( int i = 1 ; i <= n ; i ++ ) cin >> cnt[i] ;

    bitset < MAX > dp ;
    dp[0] = 1 ;

    for ( int i = 1 ; i <= n ; i ++ ) 
    {
        int count = cnt[i] ;
        for ( int x = 0 ; (1 << x) <= count ; x ++ ) 
        {
            dp |= ( dp << ( v[i] * (1 << x) )) ;
            count -= (1 << x) ;
        }
        if ( count > 0 ) dp |= (dp << ( v[i] * count )) ;
    }

    if ( dp[k] ) YES 
    else NO