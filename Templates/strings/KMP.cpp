vector < int > prefix_function ( string s )
{
    vector < int > pi ( s.size() , 0 ) ;
    for ( int i = 1 , j = 0 ; i < s.size() ; )
    {
        if ( s[i] == s[j] ) 
        {
            pi[i] = j + 1 ;
            i ++ ;
            j ++ ;
        }
        else
        {
            if ( j == 0 )
            {
                pi[i] = 0 ;
                i ++ ;
            }
            else
            j = pi[j-1] ;
        }
    }

    return pi ;
}
vector < int > match ( string s , string t )
{
    vector < int > idx ;
    vector < int > pi = prefix_function(t) ;
    for ( int i = 0 , j = 0 ; i < s.size() ; )
    {
        if ( s[i] == t[j] ) 
        {
            i ++ ;
            j ++ ;
            if ( j == t.size() ) 
            {
                idx.push_back(i-t.size()+1) ; j = pi[j-1] ;
            }
        }
        else
        {
            if ( j != 0 )
            j = pi[j-1] ;
            else
            i ++ ;
        }
    }
    return idx ;
}

//check if chars are capital or not 
vector < vector < int > > compute_automaton ( string s ) 
{
    s += '#' ;
    int n = s.size() ;

    vector < int > pi = prefix_function(s) ;
    vector < vector < int > > aut ( n , vector < int > (26) ) ;

    for ( int i = 0 ; i < n ; i ++ ) 
    {
        for ( int c = 0 ; c < 26 ; c ++ ) 
        {
            if ( i > 0 && 'a' + c != s[i] )
                aut[i][c] = aut[pi[i-1]][c] ;
            else
                aut[i][c] = i + ('a' + c == s[i] ) ;
        }
    }

    return aut ;
}

/*
    A period of a string is a prefix that can be used to generate the whole string by repeating the prefix. The last repetition may be partial. For example, the periods of abcabca are abc, abcabc and abcabca.
    ll len = pi.back() ;
    while ( len )
    {
        ans.push_back(s.size()-len) ;
        len = pi[len-1] ;
    }
    
    ans.push_back(s.size()) ;
*/

/*
    longest prefix Palindrome 

    string t = s + "#" + reversed s ;
    mx = pi.back() of t 
    
    longest suffix Palindrome 

    string t = reversed s + "#" + s ;
    mx = pi.back() of t 
*/

/*
s = "zxaaacdaaaaaf" , t = "aaa" ( m = 3 )  |  ok = match ( s , t )  // 1-indexed end
idx    :   1   2   3   4   5   6   7   8   9  10  11  12  13
string :   z   x   a   a   a   c   d   a   a   a   a   a   f
ok     :   0   0   0   0   1   0   0   0   0   1   1   1   0

k == 1 (عدد الـ substrings اللي فيها t) =
last   :   0   0   0   0   3   3   3   3   3   8   9  10  10
ans1   :   0   0   0   0   3   6   9  12  15  23  32  42  52

ll last = 0 , ans1 = 0 ;
for ( int i = 1 ; i <= n ; i ++ )
{
    if ( ok[i] ) last = i - m + 1 ;
    ans1 += last ; 
}

k >= 1 (عدد طرق اختيار 1 أو أكتر غير متداخلين)
dp     :   0   0   0   0   3   3   3   3   3  26  39  55  55
sum    :   0   0   0   0   3   6   9  12  15  41  80 135 190
sum2   :   0   0   0   0   3   9  18  30  45  86 166 301 491

start = i - m + 1  ->  start - 1 = i - m
vector < ll > dp ( n + 5 ) , pref_dp ( n + 5 ) , pref_pref ( n + 5 ) ;
for ( int i = 1 ; i <= n ; i ++ )
{
    if ( !ok[i] ) 
    {
        dp[i] = dp[i-1] ;
    }
    else 
    {
        ll start = i - m + 1 ;
        dp[i] = ( pref_pref[start-1] + ( start ) ) % mod ;
    }

    pref_dp[i] = ( pref_dp[i-1] + dp[i] ) % mod ;         // sum
    pref_pref[i] = ( pref_pref[i-1] + pref_dp[i] ) % mod ; // sum2
}

ans ( k == 1 ) = ans1                                        ( =  52 )
ans ( k >= 1 ) = pref_dp[n]                                  ( = 190 )
ans ( k >  1 ) = ( pref_dp[n] - ans1 % mod + mod ) % mod     ( = 138 )
*/
