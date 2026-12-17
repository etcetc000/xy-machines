#include "../player.cpp"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
using namespace opxy;
using namespace opxy::player;
#define require(x) do { if (!(x)) { std::fprintf(stderr,"line %d: %s\n",__LINE__,#x); std::abort(); } } while (0)

struct Rig {
    omniharp::State state{};
    Controls c{};
    Plan p{};
    void set(unsigned k, unsigned index) {
        const unsigned counts[] = {10,4,4,4,12,5,3,2};
        c.value[k] = ((2*index+1)*16384/counts[k]) << 16;
    }
    Rig() {
        c.lowest_key = 53;
        set(1,2); set(3,1); set(5,2); set(6,1); set(7,1);
    }
    void play(unsigned n, std::initializer_list<int> pitches) {
        require(omniharp::press(state,c,n,100,p));
        require(p.count == pitches.size());
        unsigned i=0;
        for (int pitch : pitches) require(p.tones[i++].pitch == pitch);
    }
    bool off(unsigned n) { return omniharp::release(state,n); }
    Display page() {
        Display d{};
        omniharp::display(state,c,d);
        return d;
    }
};

int main() {
    Rig r;
    require(!omniharp::press(r.state,r.c,52,98,r.p));
    require(!omniharp::press(r.state,r.c,77,98,r.p));
    r.play(65,{}); require(r.off(65));
    r.play(60,{60,64,67}); require(r.p.tones[0].velocity == 75);
    r.play(66,{76}); require(r.p.tones[0].velocity == 100);
    r.play(57,{57,60,64});
    require(!std::strcmp(r.page().text,"AMin"));
    require(r.page().lit == ((1u<<4)|(1u<<13)));
    r.play(65,{69}); require(!r.off(65));
    require(!r.off(57)); require(!r.off(66));
    require(r.page().lit == (1u<<7));
    require(!r.off(60)); r.play(76,{115}); require(!r.off(76));
    r.set(7,0); r.play(65,{}); require(r.off(65));
    r.set(4,7); r.play(59,{59,62,66}); require(!r.off(59));
    r.set(4,0); r.play(59,{59,62,65}); require(!r.off(59));
    r.set(1,1); r.play(53,{41}); require(!r.off(53));
    r.set(1,3); r.set(0,4); r.play(60,{48,60,64,67,71});
    r.set(2,3); r.play(65,{72,76,79,83});
    require(r.p.tones[3].delay == 18 && r.p.tones[3].velocity == 70);
    require(!r.off(65)); r.play(68,{83,79,76,72}); require(!r.off(68));
    r.play(76,{107}); require(!r.off(76)); require(!r.off(60));
    r.set(1,0); r.play(60,{}); r.c.lowest_key = 41;
    require(r.off(60)); require(!r.state.count);
    r.state={}; require(r.page().lit == 0);

    Rig v;
    v.c.shift = 1;
    require(!std::strcmp(v.page().text,"Root Close"));
    v.c.shift_value[0] = 0x30000000; // first inversion
    v.play(60,{64,67,72});
    v.set(2,1); v.play(65,{76,79,84});
    v.c.shift_value[1] = 0x40000000;
    require(!std::strcmp(v.page().text,"1st Open"));
    v.play(68,{96,100,103}); require(!v.off(68));
    require(!v.off(65)); require(!v.off(60));
    v.set(1,3); v.play(60,{48,64,72,79});
    v.c.shift = 0;
    v.play(65,{76,84,91}); require(!v.off(65));
    v.set(2,2); v.play(67,{91,84,76}); require(!v.off(67));
    require(!v.off(60));
    v.c.shift_value[0] = 0x7fffffff;
    v.c.shift_value[1] = 0x7fffffff;
    v.c.shift = 1;
    v.play(60,{48,72,88,91}); require(!std::strcmp(v.page().text,"Oct Wide"));
    require(!v.off(60));
    v.set(0,4); v.play(60,{48,71,84,88,91});
    require(!std::strcmp(v.page().text,"3rd Wide")); require(!v.off(60));
    v.c.shift_value[1] = 0x40000000;
    v.play(60,{48,71,76,84,91}); require(!v.off(60));

    // Every fixed quality, every root and all twelve strings. Include MIDI
    // limits and ensure clipped pitches never wrap or leave a sounding key.
    for (unsigned inv=0; inv<4; ++inv) for (unsigned spread=0; spread<3; ++spread)
    for (unsigned q=1; q<=9; ++q) for (unsigned low : {5u,53u,101u})
    for (unsigned key=0; key<12; ++key) for (unsigned oct=0; oct<5; ++oct) {
        Rig a;
        a.c.lowest_key=low;
        a.c.shift_value[0] = inv*0x20000000u;
        a.c.shift_value[1] = spread*0x30000000u;
        a.set(0,q); a.set(1,0); a.set(5,oct);
        a.play(low+key,{});
        int previous=-1;
        for (unsigned n=low+12; n<low+24; ++n) {
            require(omniharp::press(a.state,a.c,n,127,a.p));
            require(a.p.count <= 1);
            if (low==53 && oct==2 && !inv && !spread) require(a.p.count == 1);
            if (a.p.count) {
                int pitch=a.p.tones[0].pitch;
                require(pitch>previous && pitch<128);
                previous=pitch;
            }
            require(a.off(n) == !a.p.count);
        }
        require(a.off(low+key));
    }
}
