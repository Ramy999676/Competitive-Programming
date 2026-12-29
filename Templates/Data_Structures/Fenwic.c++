struct Fenwick
{
    int n ;
    vector<int> bit;

    const int d = 0 ;

    int merge(int a, int b)
    {
        return a + b ;
        //return a ^ b ;
    }

    Fenwick() {}
    Fenwick(vector<int>&a) { build(a) ; }
    
    void build(vector<int> &a)
    {
        n = a.size() - 1;          // a must be 1-indexed
        bit.assign(n + 1, d);

        for (int i = 1; i <= n; i++)
            add(i, a[i]);
    }

    void add ( int idx , int val )
    {
        while (idx <= n)
        {
            bit[idx] = merge ( bit[idx] , val ) ;
            idx += idx & -idx ;
        }
    }

    int pref ( int idx )
    {
        int res = d ;

        while (idx)
        {
            res = merge(res, bit[idx]) ;
            idx -= idx & -idx ;
        }

        return res ;
    }

    int query ( int l , int r )
    {
        return pref(r) - pref(l - 1) ;
        // return pref(r) ^ pref(l - 1) ;
    }
};
int main ()
{
    ll n ; cin >> n ;
    vector < int > v(n+1) ;
    for ( int i = 1 ; i <= n ; i ++ ) 
    cin >> v[i] ;

    Fenwick fw(v) ;


    cout << fw.query( 2 , 5 ) << el ;
    // add 
    fw.add ( 1 , 5 ) ;
    cout << fw.query( 1 , 1 ) << el ;

    // set add
    // fw.add ( idx , val - a[idx] ) ; a[idx] = val ;
    // set xor
    // fw.add ( idx , a[idx] ^ val ) ; a[idx] = val ;

    // update add 
    // fw.add ( idx , val ) ; a[idx] += val ;
    // update xor 
    // fw.add ( idx , val ) ; a[idx] ^= val ;
}