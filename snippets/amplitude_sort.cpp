
bool cmp(pair<ll, ll> a, pair<ll, ll> b){
    auto [x,y] = a;
    auto [u,v] = b;
    // h,kは[180, 360) degにあるときtrue
    bool h = y<0 or (y==0 and x<0);
    bool k = v<0 or (v==0 and u<0);
    if(h!=k){
        // hが[0,180), kが[180,360)のとき、正しい順番なのでtrueを返す
        // 逆の場合、誤った順番なのでfalseを返す
        // つまり、返すbool値は専らkと同じ
        return k;
    }
    // h,kのy座標の符号が同じ場合
    ll z = x*v - y*u;
    // a \times bを計算し、これが正の場合bの方が偏角が大きい
    // はじめa,bの順番で渡されたのだから、この順番で正しいのでtrueを返す
    if(z>0) return true;
    else return false;
}


int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll t;
    cin >> t;
    while(t--){
        ll n;
        cin >> n;
        vector<pair<ll, ll>> deg(n);
        rep(i,0,n){
            ll x,y;
            cin >> x >> y;
            deg[i] = make_pair(x,y);
        }

        // sortの第三変数に比較関数を代入する defaultはgreater<int>
        // 順番が正しい場合、cmp(a,b)=true, そうでない場合falseを返す必要がある
        // 他にも細かい制約アリ：https://qiita.com/threecups/items/aa1923a9922dc0a7abfe
        sort(All(deg), cmp);

        // 配列の長さを2倍にして、前半と同じ要素を格納（endにbeginからendを代入）
        deg.insert(deg.end(), deg.begin(), deg.end());

        ll cur = 0;
        ll ans = 1;
        rep(i,0,2*n){
            // cur=iの場合、cmpはfalseを返す（というか、そのように定義されなければならない）
            // したがって、curはiと一致してはいけないから、ここで1個ずらしておく必要がある。
            // 答えは2以上であることが保証されるのでこのような操作をしてよい
            chmax(cur, i+1);

            auto [x,y] = deg[i];

            // 範囲外参照防ぐ
            while(cur < 2*n){
                auto [u,v] = deg[cur];

                // 「180deg未満」は、「degがソートされているので」、「外積が正であること」と同値
                if(x*v - y*u <= 0) break;

                chmax(ans, cur - i + 1);
                cur++;
            }

            if(cur == 2*n) break;
        }
        cout << ans << endl;
    }
    cout << fixed << setprecision(30);
    return 0;
}