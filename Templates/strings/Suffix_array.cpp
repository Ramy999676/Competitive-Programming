/*
    string str = "banana";
    SuffixArray sf(str);

    cout << "Suffix Array Index & LCP:\n" ;
    for (int i = 1; i < sf.sz ; i++) // i = 0 -> i = n
    {
        cout << "SA[" << i << "] = " << sf.sa[i] 
             << "\t LCP = " << sf.lcp[i]
             << "\t Suffix = " << sf.s.substr(sf.sa[i]) << "\n";
    }
*/
struct SuffixArray 
{
    string s ;
    int sz ;
    vector < int > sa ;   // sa[i]: بداية السوفكس صاحب الترتيب رقم i أبجدياً // p[i]
    vector < int > rank ; // rank[i]: ترتيب السوفكس الذي يبدأ عند المؤشر i // c[i]
    vector < int > lcp ;  // lcp[i]: أطول بادئة مشتركة بين sa[i] و sa[i - 1]

    SuffixArray(const string& str) 
    {
        s = str + "$" ;
        sz = s.length() ;
        sa.resize(sz) ;
        rank.resize(sz) ;
        lcp.resize(sz) ;
        buildSA() ;
        buildLCP() ;
    }

private:
    void buildSA()
    {
        vector < int > c(sz) , p(sz) ;
        {
            vector < pair < char , int > > a(sz) ;
            for ( int i = 0 ; i < sz ; i ++ ) a[i] = {s[i], i} ;

            sort(a.begin(), a.end()) ;

            for ( int i = 0 ; i < sz ; i ++ ) p[i] = a[i].second ;

            c[p[0]] = 0 ;
            for ( int i = 1 ; i < sz ; i ++ ) 
            {
                c[p[i]] = c[p[i - 1]] + (a[i].first != a[i - 1].first) ;
            }
        }

        int k = 0 ;
        while ( (1 << k) < sz ) 
        {
            for ( int i = 0 ; i < sz ; i ++ ) 
            {
                p[i] = (p[i] - (1 << k) + sz) % sz ;
            }

            vector < int > cnt(sz, 0) , p_new(sz) ;
            for (int x : c) cnt[x] ++ ;
            vector < int > pos(sz, 0) ;
            for (int i = 1 ; i < sz ; i ++ ) pos[i] = pos[i - 1] + cnt[i - 1] ;
            for (int x : p) p_new[pos[c[x]] ++ ] = x ;
            p = p_new ;

            vector < int > c_new(sz) ;
            c_new[p[0]] = 0 ;
            for ( int i = 1 ; i < sz ; i ++ ) 
            {
                pair < int , int> prev = {c[p[i - 1]], c[(p[i - 1] + (1 << k)) % sz]} ;
                pair < int , int> cur  = {c[p[i]], c[(p[i] + (1 << k)) % sz]} ;
                c_new[p[i]] = c_new[p[i - 1]] + (cur != prev) ;
            }
            c = c_new ;
            k ++ ;
        }

        sa = p ;
        for ( int i = 0 ; i < sz ; i ++ ) 
        {
            rank[sa[i]] = i ;
        }
    }

    void buildLCP() 
    {
        int k = 0 ;
        for ( int i = 0 ; i < sz ; i ++ ) 
        {
            if (rank[i] == 0) 
            {
                k = 0 ;
                continue ;
            }

            int j = sa[rank[i] - 1] ;
            while (i + k < sz && j + k < sz && s[i + k] == s[j + k]) 
            {
                k ++ ;
            }

            lcp[rank[i]] = k ;
            if (k > 0) k -- ;
        }
    }
};