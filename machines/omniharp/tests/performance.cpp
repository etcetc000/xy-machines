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
    void extra(unsigned k, unsigned index) {
        const unsigned counts[] = {4,5,3,2,10,2,2,21};
        c.shift_value[k] = ((2*index+1)*16384/counts[k]) << 16;
    }
    void set(unsigned k, unsigned index) {
        const unsigned counts[] = {12,3,5,3,4,omniharp::mapCount,4,51};
        c.value[k] = ((2*index+1)*16384/counts[k]) << 16;
    }
    Rig() {
        c.lowest_key = 53; set(5,1);
        set(4,2); extra(0,2); set(7,6); extra(1,2); extra(2,1); extra(3,1);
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
    // Capture while idle, reopen with default SDK controls and edit relative
    // to the loaded value, even past the raw selector's end stops.
    for (unsigned n=0;n<21;++n) {
        Rig a,b;
        Update u{};
        u8 data[7]{}, again[7]{};
        for (unsigned i=0;i<6;++i)
            a.extra(omniharp::slots[i],n%omniharp::sizes[i]);
        require(!omniharp::update(a.state,a.c,u));
        require(!omniharp::save(a.state,data,6));
        require(omniharp::save(a.state,data,7)==7);
        require(!omniharp::load(b.state,data,6));
        require(omniharp::load(b.state,data,7));
        a.c.shift=b.c.shift=1;
        auto x=a.page(), y=b.page();
        require(!std::memcmp(x.values,y.values,sizeof x.values));
        a.c.shift=b.c.shift=0;
        a.set(6,1); b.set(6,1);
        for (unsigned key : {53u,67u}) {
            require(omniharp::press(a.state,a.c,key,100,a.p));
            require(omniharp::press(b.state,b.c,key,100,b.p));
            require(a.p.count==b.p.count);
            for (unsigned j=0;j<a.p.count;++j) {
                const auto t=a.p.tones[j], v=b.p.tones[j];
                require(t.pitch==v.pitch && t.velocity==v.velocity && t.delay==v.delay);
            }
        }
        omniharp::reset(b.state);
        require(!b.state.count && !b.state.last);
        require(omniharp::save(b.state,again,7)==7 && !std::memcmp(data,again,7));
        for (int step : {1,-1,50,-1,-50,1}) {
            for (unsigned i=0;i<6;++i) {
                b.c.shift_turns[omniharp::slots[i]]+=step;
                int value=data[i+1]+step;
                data[i+1]=value<0 ? 0 : value>=omniharp::sizes[i] ? omniharp::sizes[i]-1 : value;
            }
            require(!omniharp::update(b.state,b.c,u));
            require(omniharp::save(b.state,again,7)==7 && !std::memcmp(data,again,7));
        }
        data[6]=21;
        require(!omniharp::load(a.state,data,7));
        again[0]=2;
        require(!omniharp::load(a.state,again,7));
    }
    for (unsigned amount=0; amount<=20; ++amount) {
        Rig a;
        a.extra(7,amount);
        a.c.shift=1;
        char label[8];
        std::snprintf(label,sizeof label,"%u%%",amount*5);
        require(!std::strcmp(a.page().values[7],label));
        for (unsigned gap : {0u,1u,6u,50u})
        for (unsigned tempo : {200u,1200u,3000u})
        for (unsigned brush=0; brush<4; ++brush)
        for (unsigned vel : {1u,100u,127u})
        for (unsigned mode : {0u,1u,2u}) {
            Rig b;
            b.set(5,mode); b.set(7,gap); b.set(6,brush); b.extra(0,3);
            b.c.bpm_x10=tempo;
            if (mode==1) require(omniharp::press(b.state,b.c,53,vel,b.p));
            Rig h=b;
            h.extra(7,amount);
            unsigned note=mode==1 ? 70 : 60;
            require(omniharp::press(b.state,b.c,note,vel,b.p));
            require(omniharp::press(h.state,h.c,note,vel,h.p));
            require(h.p.count==b.p.count);
            for (unsigned j=0;j<h.p.count;++j) {
                const auto t=h.p.tones[j], ref=b.p.tones[j];
                require(t.pitch==ref.pitch && t.velocity && t.velocity<=127);
                if (!amount || !gap || !brush || (!j && mode!=1))
                    require(t.delay==ref.delay && t.velocity==ref.velocity);
                if (!ref.delay) require(!t.delay);
                else require(j && t.delay>h.p.tones[j-1].delay);
            }
        }
    }
    Rig repeat;
    repeat.set(5,0); repeat.set(6,1); repeat.set(7,15); repeat.extra(7,7);
    bool timing=false, dynamics=false;
    for (unsigned n=0;n<16;++n) {
        const auto previous=repeat.p.tones[2];
        repeat.play(72,{60,62,64,69});
        const auto t=repeat.p.tones[2];
        timing |= n && t.delay!=previous.delay;
        dynamics |= n && t.velocity!=previous.velocity;
        repeat.off(72);
    }
    require(timing && dynamics);
    // Song starts on either half and transposes the same physical shapes.
    Rig song;
    song.set(5,0);
    song.play(72,{60,62,64,69});
    require(song.page().lit == (1u<<19));
    require(!song.off(72));
    song.set(2,1); song.set(6,2);
    song.play(60,{69,67,64,60}); require(song.p.tones[2].delay == 12);
    require(!song.off(60));
    for (unsigned tonic=0; tonic<12; ++tonic)
    for (unsigned style=0; style<3; ++style)
    for (unsigned inv=0; inv<5; ++inv)
    for (unsigned spread=0; spread<3; ++spread)
    for (unsigned bed=0; bed<4; ++bed) {
        Rig a;
        a.set(5,0); a.set(0,tonic); a.set(1,style); a.set(2,inv);
        a.set(3,spread); a.extra(0,bed);
        for (unsigned note=53; note<77; ++note) {
            require(omniharp::press(a.state,a.c,note,100,a.p));
            require(a.p.count>=3 && a.p.count<=max_tones);
            for (u32 j=0; j<a.p.count; ++j)
                require((0xab5u >> ((a.p.tones[j].pitch+12-tonic)%12)) & 1);
            require(!a.off(note));
        }
    }

    Rig home;
    home.set(5,0); home.set(2,1);
    home.play(53,{60,64,67}); home.off(53);
    home.play(55,{53,57,60}); home.off(55);
    home.play(57,{64,67,71}); home.off(57);
    home.play(59,{55,59,62}); home.off(59);
    home.play(62,{57,60,64}); home.off(62);
    home.play(64,{62,65,69}); home.off(64);
    home.play(65,{60,64,67,71}); home.off(65);
    // A, B and the return all have fixed addresses. The previous note must
    // never influence Root, including while crossing section boundaries.
    for (unsigned genre=0; genre<4; ++genre)
    for (unsigned bank=2; bank<18; ++bank) {
        Rig a;
        a.set(4,genre); a.set(5,bank); a.set(2,1);
        const char* seq=omniharp::maps[omniharp::mapping(a.c)].degrees;
        require(std::strlen(seq)==16 && std::strncmp(seq,seq+8,8));
        for (unsigned i=0; i<24; ++i) {
            require(omniharp::press(a.state,a.c,53+i,100,a.p));
            const Plan before=a.p;
            require(!a.off(53+i));
            for (unsigned j=0; j<24; ++j) {
                require(omniharp::press(a.state,a.c,53+j,100,a.p));
                require(!a.off(53+j));
                require(omniharp::press(a.state,a.c,53+i,100,a.p));
                require(before.count==a.p.count);
                for (unsigned k=0;k<before.count;++k)
                    require(before.tones[k].pitch==a.p.tones[k].pitch);
                require(!a.off(53+i));
            }
        }
        for (unsigned i=0; i<8; ++i) {
            const auto first=omniharp::chord(a.c,53+i);
            const auto last=omniharp::chord(a.c,69+i);
            require(first.base==last.base && first.quality!=last.quality);
        }
    }

    Rig lift;
    lift.set(5,2); lift.set(2,1);
    lift.play(53,{60,64,67});
    require(!std::strcmp(lift.page().text,"CMaj Lift A [1]5641255"));
    require(!lift.off(53));
    lift.play(54,{55,59,62}); require(!lift.off(54));
    lift.play(55,{57,60,64}); require(!lift.off(55));
    lift.play(56,{53,57,60}); require(!lift.off(56));
    for (unsigned book=0; book<4; ++book)
    for (unsigned map=2; map<omniharp::mapCount; ++map)
    for (unsigned tonic=0; tonic<12; ++tonic)
    for (unsigned style=0; style<3; ++style) {
        Rig a;
        a.set(4,book); a.set(5,map); a.set(0,tonic); a.set(1,style);
        for (unsigned n=53; n<77; ++n) {
            require(omniharp::press(a.state,a.c,n,100,a.p));
            require(a.p.count>=3);
            for (u32 j=0; j<a.p.count; ++j)
                require((0xab5u >> ((a.p.tones[j].pitch+12-tonic)%12)) & 1);
            require(std::strlen(a.page().text)<sizeof(Display::text));
            require(!a.off(n));
        }
    }

    Rig expressive;
    expressive.set(5,0); expressive.extra(1,3); expressive.extra(3,0);
    expressive.play(60,{72,76,79,81,84});
    expressive.c.shift=1;
    require(!std::strcmp(expressive.page().values[3],"Double"));
    require(!expressive.off(60));
    for (unsigned tempo : {200u,600u,900u,1200u,1780u,2400u,3000u}) {
        for (unsigned speed=0; speed<51; ++speed) {
            Rig t;
            t.c.bpm_x10=tempo;
            t.set(4,0); t.set(5,2); t.set(6,1); t.set(7,speed);
            require(!std::strcmp(t.page().values[4],"Beats"));
            require(!std::strcmp(t.page().values[5],"BoomBap"));
            char label[8];
            std::snprintf(label,sizeof label,"%ums",2*speed);
            require(!std::strcmp(t.page().values[7],label));
            for (unsigned brush=0;brush<4;++brush) {
                t.set(6,brush);
                require(omniharp::press(t.state,t.c,53,100,t.p));
                require(t.p.count>=3);
                for (unsigned j=0;j<t.p.count;++j) {
                    unsigned ticks=brush ? (j*2*speed*tempo+1250)/2500 : 0;
                    if (brush && speed && ticks<j) ticks=j;
                    require(t.p.tones[j].delay==ticks);
                    require(t.state.onset[j]==(ticks*2560+tempo/2)/tempo);
                }
                require(!t.off(53));
            }
        }
    }
    Rig zero;
    zero.set(6,1); zero.set(7,0); zero.extra(4,4);
    zero.play(60,{60,64,67,71});
    zero.play(65,{72,76,79,83});
    for (unsigned j=0;j<zero.p.count;++j) require(!zero.p.tones[j].delay);

    Rig flow;
    flow.play(60,{60,64,67}); require(!flow.off(60));
    flow.play(57,{60,64,69}); require(!std::strcmp(flow.page().text,"AMin/C"));
    flow.play(53,{60,65,69}); require(!flow.off(53));
    flow.play(65,{72}); require(!flow.off(65)); require(!flow.off(57));
    flow.play(53,{60,65,69}); require(!flow.off(53));
    flow.play(55,{59,62,67}); require(!flow.off(55));
    flow.play(60,{60,64,67}); require(!flow.off(60));
    flow.play(61,{60,64,67,71}); require(!flow.off(61));

    // Walk every ordered pair in every key. Bass, backing and all
    // twelve strings must belong to the same scale under all spreads.
    for (unsigned tonic=0; tonic<12; ++tonic)
    for (unsigned spread=0; spread<3; ++spread)
    for (unsigned from=53; from<65; ++from)
    for (unsigned to=53; to<65; ++to) {
        Rig a;
        a.extra(0,3); a.set(0,tonic);
        a.c.value[3] = spread*0x30000000u;
        auto in_key = [tonic](unsigned pitch) {
            return (0xab5u >> ((pitch+12-tonic)%12)) & 1;
        };
        require(omniharp::press(a.state,a.c,from,100,a.p));
        require(!a.off(from));
        require(omniharp::press(a.state,a.c,to,100,a.p));
        require(a.p.count == 4 || a.p.count == 5);
        const Plan bed = a.p;
        for (u32 j=0; j<bed.count; ++j) require(in_key(bed.tones[j].pitch));
        int prev = -1;
        for (unsigned n=65; n<=76; ++n) {
            require(omniharp::press(a.state,a.c,n,100,a.p));
            require(a.p.count == 1);
            int pitch = a.p.tones[0].pitch;
            require(in_key(pitch) && pitch>prev);
            if (n-64 < bed.count) require(pitch == bed.tones[n-64].pitch + 12);
            prev = pitch;
            require(!a.off(n));
        }
        require(!a.off(to));
    }

    Rig r;
    r.c.value[2] = 0x20000000; // manual root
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
    r.extra(3,0); r.play(65,{}); require(r.off(65));
    r.set(0,7); r.play(60,{55,59,62}); require(!r.off(60));
    r.set(0,0); r.play(59,{59,62,67}); require(!r.off(59));
    r.extra(0,1); r.play(53,{41}); require(!r.off(53));
    r.extra(0,3); r.extra(4,4); r.play(60,{48,60,64,67,71});
    r.set(6,3); r.play(65,{72,76,79,83});
    require(r.p.tones[3].delay == 17 && r.p.tones[3].velocity == 70);
    require(!r.off(65)); r.play(68,{83,79,76,72}); require(!r.off(68));
    r.play(76,{107}); require(!r.off(76)); require(!r.off(60));
    r.extra(0,0); r.play(60,{}); r.c.lowest_key = 41;
    require(r.off(60)); require(!r.state.count);
    r.state={}; require(r.page().lit == 0);

    Rig v;
    v.c.shift = 0;
    require(!std::strcmp(v.page().values[2],"Flow"));
    v.c.value[2] = 0x40000000; // first inversion
    v.play(60,{64,67,72});
    v.set(6,1); v.play(65,{76,79,84});
    v.c.value[3] = 0x40000000;
    require(!std::strcmp(v.page().values[2],"1st") && !std::strcmp(v.page().values[3],"Open"));
    v.play(68,{96,100,103}); require(!v.off(68));
    require(!v.off(65)); require(!v.off(60));
    v.extra(0,3); v.play(60,{48,64,72,79});
    v.c.shift = 0;
    v.play(65,{76,84,91}); require(!v.off(65));
    v.set(6,2); v.play(67,{91,84,76}); require(!v.off(67));
    require(!v.off(60));
    v.c.value[2] = 0x7fffffff;
    v.c.value[3] = 0x7fffffff;
    v.c.shift = 0;
    v.play(60,{48,72,88,91}); require(!std::strcmp(v.page().values[3],"Wide"));
    require(!v.off(60));
    v.extra(4,4); v.play(60,{48,71,84,88,91});
    require(!std::strcmp(v.page().values[2],"3rd")); require(!v.off(60));
    v.c.value[3] = 0x40000000;
    v.play(60,{48,71,76,84,91}); require(!v.off(60));

    // Every fixed quality, every root and all twelve strings. Include MIDI
    // limits and ensure clipped pitches never wrap or leave a sounding key.
    for (unsigned inv=0; inv<4; ++inv) for (unsigned spread=0; spread<3; ++spread)
    for (unsigned q=1; q<=9; ++q) for (unsigned low : {5u,53u,101u})
    for (unsigned key=0; key<12; ++key) for (unsigned oct=0; oct<5; ++oct) {
        Rig a;
        a.c.lowest_key=low;
        a.c.value[2] = ((2*inv+3)*16384/5)<<16;
        a.c.value[3] = spread*0x30000000u;
        a.extra(4,q); a.extra(0,0); a.extra(1,oct);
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
