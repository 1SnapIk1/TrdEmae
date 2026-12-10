ll rev(ll a,ll m) {
    if (a==1) {
        return 1;
    }
    return (1-1ll*rev(m%a,a)*m)/a+m;
}
//рааботает без простого модуля
