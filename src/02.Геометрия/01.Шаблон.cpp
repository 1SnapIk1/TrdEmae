#define PI acos(-1.0)
struct vec {
    dll x, y;
 
    vec(dll tx, dll ty) {
        x = tx;
        y = ty;
    }
 
    vec() {
    }
 
    vec operator+(vec &b) {
        return {x + b.x, y + b.y};
    }
 
    vec operator-(vec &b) {
        return {x - b.x, y - b.y};
    }
 
    dll operator*(vec &b) {
        return x * b.x + y * b.y;
    }
 
    dll operator^(vec &b) {
        return x * b.y - y * b.x;
    }
 
    ll len2() {
        return x * x + y * y;
    }
 
    dll len() {
        return sqrtl(len2());
    }
 
    dll get_angle(vec b) {
        return atan2l((dll) ((*this) ^ b), (dll) ((*this) * b));
    }
 
    void turn(dll angle) {
        vec c;
        c.x = x * cos(angle) - y * sin(angle);
        c.y = x * sin(angle) + cos(angle) * y;
        x = c.x;
        y = c.y;
    }
 
 
    friend ostream& operator<<(ostream &out,vec &a) {
        return out<<a.x<<" "<<a.y<<"\n";
    }
    friend istream& operator>>(istream &in,vec &a) {
        return in>>a.x>>a.y;
    }
};