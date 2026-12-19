#include <opxy/player.hpp>

namespace omniharp {
using namespace opxy;
using namespace opxy::player;

enum Quality { Auto, Maj, Min, Seven, Maj7, Min7, Aug, Dim, Sus4, Add9, DominantFirst, Min9, Six, Min6, Sus2, Min11, Major9, Minor9, Nine, SixNine };
struct Shape { const char* name; u8 size, interval[4]; };
// Add9 is voiced with the ninth folded into the octave for ordered strings.
const Shape shapes[] = {
    {"Auto",0,{}}, {"Maj",3,{0,4,7}}, {"Min",3,{0,3,7}},
    {"7",4,{0,4,7,10}}, {"Maj7",4,{0,4,7,11}}, {"Min7",4,{0,3,7,10}},
    {"Aug",3,{0,4,8}}, {"Dim",3,{0,3,6}}, {"Sus4",3,{0,5,7}}, {"Add9",4,{0,2,4,7}},
    {"V/3",3,{0,3,8}}, {"madd9",4,{0,2,3,7}},
    {"6",4,{0,4,7,9}}, {"m6",4,{0,3,7,9}}, {"sus2",3,{0,2,7}},
    {"madd11",4,{0,3,5,7}},
    // Fold ninths into the hand and omit the fifth to keep four voices.
    {"Maj9",4,{0,2,4,11}}, {"m9",4,{0,2,3,10}}, {"9",4,{0,2,4,10}},
    {"6/9",4,{0,2,4,9}}
};
const char* const names[] = {"C","Db","D","Eb","E","F","Gb","G","Ab","A","Bb","B"};
const char* const styles[] = {"Plain","Rich","Air"};
const char* const positions[] = {"Flow","Root","1st","2nd","3rd"};
const char* const widths[] = {"Close","Open","Wide"};
const char* const relatives[] = {"C/Am","Db/Bbm","D/Bm","Eb/Cm","E/Dbm","F/Dm","Gb/Ebm","G/Em","Ab/Fm","A/Gbm","Bb/Gm","B/Abm"};
const char* const beds[] = {"Mute","Bass","Chord","Full"};
const char* const brushes[] = {"Pick","Up","Down","Alt"};
const u32 gap_count=51;

// One player tick lasts 2500 / bpm_x10 milliseconds. Fall back to the
// original 120 BPM spacing when stock has no valid tempo to publish.
u32 tempo_x10(const Controls& c) {
    return c.bpm_x10 >= 200 && c.bpm_x10 <= 3000 ? c.bpm_x10 : 1200;
}

u32 gap_ms(const Controls& c) {
    return 2*choice(c.value[7],gap_count);
}

// Round each onset from the initial strike so the timing error does not
// accumulate. Keep positive gaps audible even at a slow transport tempo.
u32 strum_delay(u32 gap, u32 index) {
    const u32 ticks=(gap*index+1250)/2500;
    return gap && ticks<index ? index : ticks;
}

void amount_label(char* out, u32 ms, bool percent) {
    if (ms>=100) *out++='1';
    if (ms>=10) *out++=char('0'+ms/10%10);
    *out++=char('0'+ms%10);
    if (percent) *out++='%';
    else { *out++='m'; *out++='s'; }
    *out=0;
}

const char* const octaves[] = {"-2","-1","0","+1","+2"};
const char* const touches[] = {"Soft","Even","Hard"};

// Index into the ascending chord, rotating before spacing. Open alternates
// voices across octaves. Wide separates the bottom voice from the rest.
// Continue stepwise above the top voice so long sweeps stay in range.
i32 voicing(const Shape& shape, const Controls& c, u32 index, u32 inversion) {
    const u32 n = shape.size;
    const u32 spread = choice(c.value[3],3);
    u32 degree = index;
    if (spread == 1) {
        const u8 open3[] = {0,2,4};
        const u8 open4[] = {0,2,5,7};
        if (index < n) degree = n == 3 ? open3[index] : open4[index];
        else degree += n == 3 ? 2 : 4;
    } else if (spread == 2 && index) {
        degree += n;
    }
    degree += inversion;
    return 12*(degree/n) + shape.interval[degree%n];
}

struct Position { u8 inv; i8 shift; };
// Six meaningful Shift controls, shared by a track's patterns. Top/Hold
// occupies one selector, just as on the panel. Reserved slots stay unused.
const u8 slots[] = {0,1,2,3,4,7};
const u8 sizes[] = {4,5,3,2,10,21};
struct Settings {
    u32 turns[6];
    u8 index[6];
    bool captured, restored;
};

struct State {
    Settings settings;
    Position positions[128];
    i32 previous[4];
    u8 voices;
    u8 held[24], count, last; // MIDI note + 1, newest root at the end
    u8 muted[128], strings[128]; // indexed by input note, even after octave shifts
    u32 strike;
    u16 onset[8];
    u8 played[8], strength, sounding;
    bool down;
};

// A new player gets the SDK's default Shift words even after project load.
// Follow relative encoder movement from the restored position, including
// when the SDK's own selector would already be at a stop.
u32 setting(const Settings& a, const Controls& c, u32 i) {
    const u32 k=slots[i], last=sizes[i]-1;
    if (!a.restored) return choice(c.shift_value[k],sizes[i]);
    const u32 delta=u32(c.shift_turns[k])-a.turns[i];
    const u32 pos=a.index[i];
    if (delta>0x7fffffffu) return 0u-delta>pos ? 0 : pos+delta;
    return delta>last-pos ? last : pos+delta;
}

void capture(Settings& a, const Controls& c) {
    for (u32 i=0;i<6;++i) {
        a.index[i]=u8(setting(a,c,i));
        a.turns[i]=u32(c.shift_turns[slots[i]]);
    }
    a.captured=true;
}

Controls effective(const State& s, const Controls& input) {
    Controls c=input;
    if (s.settings.restored) for (u32 i=0;i<6;++i)
        c.shift_value[slots[i]]=i32(((2*setting(s.settings,input,i)+1)*16384/sizes[i])<<16);
    return c;
}

bool update(State& s, const Controls& c, Update&) {
    capture(s.settings,c);
    return false;
}

void reset(State& s) {
    const Settings kept=s.settings;
    s=State{};
    s.settings=kept;
}

u32 save(const State& s, u8* out, u32 capacity) {
    if (!s.settings.captured || capacity<7) return 0;
    out[0]=1;
    for (u32 i=0;i<6;++i) out[i+1]=s.settings.index[i];
    return 7;
}

bool load(State& s, const u8* in, u32 size) {
    if (size!=7 || in[0]!=1) return false;
    Settings a{};
    for (u32 i=0;i<6;++i) {
        if (in[i+1]>=sizes[i]) return false;
        a.index[i]=in[i+1];
    }
    a.captured=a.restored=true;
    s.settings=a;
    return true;
}

struct Chord { i32 base; u32 quality; };

// Two keyboard layouts followed by two eight-step phrases and a coloured return.
// 1 is the major tonic, 6 its relative minor. No clock or hidden cursor.
struct Map { const char* name; const char* degrees; };
const Map maps[] = {
    {"Song",""}, {"Harp",""},
    {"Lift","15641255" "64154251"},
    {"Dusk","64516345" "64154236"},
    {"Soul","25163625" "14564251"},
    {"Home","14511645" "34162451"},
    {"Rain","64354265" "63414236"},
    {"Glow","43651436" "42153645"},
    {"Orbit","16251364" "32564251"},
    {"Deep","62564635" "64152436"},
    {"Bloom","41565146" "43251641"},
    {"Night","65436423" "45365423"},
    {"Float","13453245" "62514251"},
    {"Drive","51456154" "25651434"},
    {"Ease","14251432" "62543251"},
    {"Amber","36414263" "25365425"},
    {"Wave","45615416" "32541251"},
    {"Haze","24634152" "53624515"},
    {"BoomBap","62626463" "36262463"},
    {"LoFi","42623624" "24251365"},
    {"Dilla","26364643" "36326145"},
    {"Dust","63264642" "23625436"},
    {"Chop","14646134" "14356251"},
    {"Trap","63636465" "61634243"},
    {"Drill","66366364" "63365643"},
    {"Grime","24622432" "62324156"},
    {"Dub","15154545" "51541451"},
    {"Roots","14144145" "15451645"},
    {"Afro","41654651" "14562515"},
    {"Amapno","16424162" "61423451"},
    {"Garage","26544316" "62351465"},
    {"House","46451465" "45651365"},
    {"Disco","25144512" "14523625"},
    {"Techno","61614141" "64645153"},
    {"Neo","13624325" "16436251"},
    {"Slow","13624321" "62153645"},
    {"RNB","46153216" "23561425"},
    {"Gospel","14153614" "45642511"},
    {"Church","14622151" "41514625"},
    {"Motown","16245415" "21456251"},
    {"Funk","25252424" "54516255"},
    {"Pocket","26255262" "21423651"},
    {"Piano","13562465" "14346251"},
    {"Jazz","36522511" "62525145"},
    {"Waltz","12151541" "24153625"},
    {"Bossa","14262515" "36154251"},
    {"Samba","16152521" "14613251"},
    {"Quiet","43263262" "61432515"},
    {"Velvet","61324625" "24536236"},
    {"Late","32652461" "35364251"},
    {"Score","16436413" "43516245"},
    {"Pines","14634136" "63142651"},
    {"Dawn","15141561" "41462541"},
    {"Dunes","65643436" "65634263"},
    {"Noir","63242365" "64325436"},
    {"Ghost","62643634" "43642513"},
    {"Stars","15463146" "51642351"},
    {"Glass","12142421" "41214525"},
    {"Drift","14122124" "61643215"},
    {"Cloud","41422146" "43125641"},
    {"Shore","15165141" "41615245"},
    {"Folk","15424154" "15124561"},
    {"Indie","41531641" "51342651"},
    {"Dream","43154163" "36125141"},
    {"City","15624324" "45316245"},
    {"End","16544215" "45114251"},
};
const u32 mapCount = 18;
const char* const books[] = {"Beats","Soul","Core","Film"};
u32 mapping(const Controls& c) {
    const u32 slot = choice(c.value[5],mapCount);
    const u32 offsets[] = {16,32,0,48};
    return slot < 2 ? slot : slot + offsets[choice(c.value[4],4)];
}
bool harp(const Controls& c) { return mapping(c) == 1; }
u32 manual(const Controls& c) { return harp(c) ? choice(c.shift_value[4],10) : 0; }

// The physical keyboard starts on F. Every named tune is A, B, then A+.
// Roles on the white keys are I, IV, iii, V, I6, vi and ii.
const char songDegrees[] = "114432516652";
u32 pad_index(const Controls& c, u32 note) {
    return (note+144-c.lowest_key)%24;
}
u32 degree_at(u32 map,u32 pad) {
    return (map ? maps[map].degrees[pad>=16 ? pad-16 : pad] : songDegrees[pad%12])-'1';
}
u32 colour_at(const Controls& c, u32 map, u32 pad) {
    const u32 style=choice(c.value[1],3);
    if (!map) {
        const u32 k=pad%12;
        const bool black=k==1 || k==3 || k==5 || k==8 || k==10;
        return (style+(black?1:0)+(pad>=12?1:0))%3;
    }
    const u32 genre=choice(c.value[4],4);
    const u32 step=pad%8;
    // Keep repeated roots moving, and let the last phrase breathe.
    const bool answer=step && degree_at(map,pad)==degree_at(map,pad-1);
    const u32 accent=genre==1 ? (step%2==0) : genre==3 ? (step%4==0 ? 2 : 0)
                    : genre==0 ? (step%4==2) : 0;
    return (style+accent+(answer?1:0)+(pad>=16?1:0))%3;
}

Chord chord(const Controls& c, u32 note) {
    if (manual(c)) return {i32(note),manual(c)};
    const u32 map=mapping(c);
    const u32 pad=pad_index(c,note);
    const u32 tonic=choice(c.value[0],12);
    if (map!=1) {
        const u32 deg=degree_at(map,pad);
        const u8 intervals[]={0,2,4,5,7,9};
        const u8 qualities[3][6]={
            {Maj,Min,Min,Maj,Maj,Min},
            {Maj7,Min7,Min7,Maj7,Seven,Min7},
            {Add9,Min9,Min11,Add9,Sus4,Min11}
        };
        const u32 colour=colour_at(c,map,pad);
        u32 quality=qualities[colour][deg];
        if (!map && pad%12==7) {
            const u8 resolve[]={Six,SixNine,Sus2};
            quality=resolve[colour];
        } else if (map && choice(c.value[4],4)==1 && colour==1) {
            const u8 soul[]={Major9,Minor9,Min7,Major9,Nine,Minor9};
            quality=soul[deg];
        }
        const u32 pc=tonic+intervals[deg];
        return {i32(c.lowest_key)+i32((pc+12-c.lowest_key%12)%12),quality};
    }
    // Harp retains its original split and chromatic root fingering.
    const u8 table[3][12] = {
        {Maj,Maj7,Min,Min7,Min,Maj,Maj7,Maj,Seven,Min,Min7,DominantFirst},
        {Maj7,Six,Min7,Min6,Min7,Maj7,Six,Seven,Sus4,Min7,Min9,Seven},
        {Add9,Sus2,Min9,Sus4,Min11,Add9,Sus2,Sus4,Sus2,Min11,Sus4,Sus2}
    };
    const u32 key=(pad+5)%12;
    const u32 style=choice(c.value[1],3);
    const u8 degree[] = {0,0,2,2,4,5,5,7,7,9,9,11};
    const u32 pc = (key == 11 && style ? 7 : degree[key]) + choice(c.value[0],12);
    const i32 base = i32(c.lowest_key) + i32((pc+12-c.lowest_key%12)%12);
    return {base,table[style][key]};
}

Position position(const State& s, const Controls& c, u32 note) {
    const u32 mode = choice(c.value[2],5);
    if (mode) return {u8(mode-1),0};
    if (manual(c)) return {};
    return s.positions[note];
}

i32 distance(i32 a, i32 b) { return a > b ? a-b : b-a; }

// Match voices low to high. Keep the low voice near the keyboard split
// so long progressions cannot walk indefinitely up or down the keyboard.
void remember(State& s, const Controls& c, u32 note, Chord ch) {
    const Shape& shape = shapes[ch.quality];
    Position best{};
    if (!manual(c) && !choice(c.value[2],5)) {
        i32 cost = 100000;
        const i32 lift = 12*(i32(choice(c.shift_value[1],5))-1);
        for (u8 inv=0; inv<shape.size; ++inv) {
            i32 offsets[4];
            for (u32 i=0; i<shape.size; ++i) offsets[i]=voicing(shape,c,i,inv);
            const i32 highest = lift + voicing(shape,c,11,inv);
            for (i32 shift=-12; shift<=12; shift+=12) {
                const i32 base = ch.base+shift;
                const i32 low = base+offsets[0];
                if (low < 0 || base+offsets[shape.size-1] > 127 ||
                    distance(low,i32(c.lowest_key)+5) > 8) continue;
                i32 score = distance(low,ch.base);
                // Prefer a complete string bank when the MIDI ceiling is near.
                if (harp(c) && (base+highest > 127 || low+lift < 0)) score += 1000;
                // Avoid a major seventh rubbing against the root at the bottom.
                if (offsets[1]-offsets[0] == 1) score += 32;
                for (u32 i=0; i<shape.size && i<s.voices; ++i)
                    score += 4*distance(base+offsets[i],s.previous[i]);
                if (score < cost) {
                    cost = score;
                    best = {inv,i8(shift)};
                }
            }
        }
    }
    s.positions[note] = best;
    const Position pos = position(s,c,note);
    s.voices = shape.size;
    for (u32 i=0; i<shape.size; ++i)
        s.previous[i] = ch.base+pos.shift+voicing(shape,c,i,pos.inv);
}

u32 selected(const State& s, const Controls& c) {
    if (s.count) return s.held[s.count-1];
    return !harp(c) || choice(c.shift_value[3],2) ? s.last : 0;
}

void add(Plan& plan, i32 pitch, u32 velocity, u32 delay) {
    if (pitch < 0 || pitch > 127 || plan.count >= max_tones) return;
    plan.tones[plan.count++] = Tone{u8(pitch),u8(velocity),u16(delay)};
}

u32 humanize(const Controls& c) {
    return 5*choice(c.shift_value[7],21);
}

// Per-stroke seed. Use high bits for independent, bounded string deviations.
i32 variation(u32& seed) {
    seed = seed*1664525u+1013904223u;
    return i32(seed>>27)-16;
}

void humanize_stroke(Plan& plan, u32 start, u32 pace, u32 amount, u32 strike) {
    if (!amount || !pace || plan.count<=start+1) return;
    u32 seed = (strike+1)*2654435769u;
    const i32 sweep = variation(seed);
    const i32 accent = variation(seed)/2;
    u32 elapsed = 0, last = 0;
    for (u32 i=start; i<plan.count; ++i) {
        Tone& tone = plan.tones[i];
        const i32 index = i32(i-start);
        if (index) {
            // Centre the speed curve across the gaps. A little independent
            // jitter keeps consecutive strokes from tracing the same arc.
            const i32 curve = 2*index-i32(plan.count-start);
            const i32 delta = (sweep*curve/3 + variation(seed))*i32(amount)/100;
            elapsed += pace*u32(100+delta);
            const u32 ticks = (elapsed+125000)/250000;
            last = ticks>last ? ticks : last+1;
            tone.delay = u16(last);
        }
        const i32 weight = accent+variation(seed)+6-3*index;
        const i32 v = (tone.velocity*(10000+weight*i32(amount))+5000)/10000;
        tone.velocity = u8(v<1 ? 1 : v>127 ? 127 : v);
    }
}

bool press(State& s, const Controls& input, u32 note, u32 velocity, Plan& plan) {
    capture(s.settings,input);
    const Controls c=effective(s,input);
    plan.count = 0;
    const u32 key = note - c.lowest_key;
    if (note >= 128 || key >= 24) return false;
    const u32 brush = choice(c.value[6],4);
    const u32 pace = gap_ms(c)*tempo_x10(c);
    if (key < 12 || !harp(c)) {
        for (u32 i=0; i<s.count; ++i) if (s.held[i] == note+1) return true;
        if (s.count == 24) return false;
        s.last = u8(note+1);
        s.held[s.count++] = s.last;
        const u32 bed = choice(c.shift_value[0],4);
        const Chord ch = chord(c,note);
        remember(s,c,note,ch);
        const Shape& shape = shapes[ch.quality];
        const u32 touch = choice(c.shift_value[2],3);
        const u32 hit = harp(c) || touch == 1 ? velocity :
                        touch == 0 ? (velocity*2+2)/3 : (velocity+128)/2;
        const u32 level = !harp(c) && bed < 2 ? (hit+1)/2 : (hit*3+3)/4;
        const i32 lift = harp(c) ? 0 : (i32(choice(c.shift_value[1],5))-2)*12;
        if (bed == 1 || bed == 3) add(plan,ch.base+lift-12,level,0);
        if (bed >= 2 || !harp(c)) {
            const bool sweep = !harp(c) && brush;
            const bool down = sweep && (brush == 2 || (brush == 3 && s.down));
            if (sweep && brush == 3) s.down = !s.down;
            const u32 start = plan.count;
            for (u32 i=0; i<shape.size; ++i)
                add(plan,lift+s.previous[down ? shape.size-1-i : i],level,sweep ? strum_delay(pace,i) : 0);
            // Double the lowest chord voice above the highest, never in unison.
            if (!harp(c) && !choice(c.shift_value[3],2)) {
                i32 top = s.previous[0]+12;
                while (top <= s.previous[shape.size-1]) top += 12;
                add(plan,lift+top,(level+1)/2,sweep ? strum_delay(pace,shape.size) : 0);
            }
            if (sweep) humanize_stroke(plan,start,pace,humanize(c),s.strike);
        }
    } else {
        const u32 root = selected(s,c);
        if (root) {
            s.strings[note] = u8(key-11);
            const Chord ch = chord(c,root-1);
            const Position pos = position(s,c,root-1);
            const Shape& shape = shapes[ch.quality];
            const i32 base = ch.base + pos.shift + 12*(i32(choice(c.shift_value[1],5))-1);
            const bool down = brush == 2 || (brush == 3 && s.down);
            if (brush == 3) s.down = !s.down;
            const u32 touch = choice(c.shift_value[2],3);
            const u32 level = touch == 0 ? (velocity*2+2)/3 :
                              touch == 2 ? (velocity+128)/2 : velocity;
            for (u32 i=0; i<(brush ? shape.size : 1u); ++i) {
                const i32 index = i32(key)-12 + (down ? -i32(i) : i32(i));
                if (index < 0 || index >= 12) break;
                const i32 pitch = base + voicing(shape,c,u32(index),pos.inv);
                add(plan,pitch,(level*(10-i)+9)/10,strum_delay(pace,plan.count));
            }
            if (brush) humanize_stroke(plan,0,pace,humanize(c),s.strike);
        }
    }
    s.sounding = u8(plan.count);
    const u32 tempo = tempo_x10(c);
    for (u32 i=0; i<plan.count; ++i) {
        s.played[i] = plan.tones[i].pitch;
        s.onset[i] = u16((plan.tones[i].delay * 2560u + tempo/2) / tempo);
    }
    s.strength = u8(velocity);
    ++s.strike;
    s.muted[note] = !plan.count;
    return true;
}

bool release(State& s, u32 note) {
    if (note >= 128) return false;
    for (u32 i=0; i<s.count; ++i) {
        if (s.held[i] != note+1) continue;
        --s.count;
        for (; i<s.count; ++i) s.held[i] = s.held[i+1];
        if (s.count) s.last = s.held[s.count-1];
        break;
    }
    s.strings[note] = 0;
    const bool silent = s.muted[note];
    s.muted[note] = 0;
    return silent;
}

void label(char* dst, const char* src) {
    while (*src) *dst++ = *src++;
    *dst = 0;
}

void display(const State& s, const Controls& raw, Display& d) {
    const Controls c=effective(s,raw);
    const u32 root = selected(s,c);
    d.lit = 0;
    if (root) {
        d.lit = 1u << ((root-1+144-c.lowest_key)%24);
        const Chord ch = chord(c,root-1);
        const Position pos = position(s,c,root-1);
        const Shape& shape = shapes[ch.quality];
        const char* name = names[(ch.base+12+(ch.quality==DominantFirst ? 8 : 0))%12];
        label(d.text,name);
        char* end = d.text + (name[1] ? 2 : 1);
        if (ch.quality != DominantFirst) {
            label(end,shape.name);
            while (*end) ++end;
        }
        const u32 bass = (ch.base+12+voicing(shape,c,0,pos.inv))%12;
        if (bass != u32((ch.base+12+(ch.quality==DominantFirst ? 8 : 0))%12)) {
            *end++ = '/';
            label(end,names[bass]);
        }
    } else label(d.text,"Pick root");
    const u32 map = mapping(c);
    if (map >= 2) {
        char* at = d.text;
        if (!root) at[0]=0;
        while (*at) ++at;
        // Leave 14 bytes for the eight steps, cursor and terminator.
        if (at-d.text<=9) {
            *at++ = ' ';
            label(at,maps[map].name);
            while (*at) ++at;
        }
        const u32 pad = root ? pad_index(c,root-1) : 0;
        *at++ = ' ';
        *at++ = pad<8 ? 'A' : pad<16 ? 'B' : '+';
        *at++ = ' ';
        for (u32 i=0; i<8; ++i) {
            if (root && i==pad%8) *at++ = '[';
            *at++ = char('1'+degree_at(map,pad/8*8+i));
            if (root && i==pad%8) *at++ = ']';
        }
        *at=0;
    }
    if (c.shift) {
        const char* const fields[] = {"Auto","Maj","Min","7","Maj7","Min7","Aug","Dim","Sus4","Add9"};
        label(d.text,harp(c) ? fields[manual(c)] : (choice(c.shift_value[3],2) ? "Solo" : "Double"));
        char* at = d.text;
        while (*at) ++at;
        *at++ = ' ';
        label(at,octaves[choice(c.shift_value[1],5)]);
        while (*at) ++at;
        *at++ = ' ';
        label(at,touches[choice(c.shift_value[2],3)]);
        while (*at) ++at;
        label(at,harp(c) ? (choice(c.shift_value[3],2) ? " Hold" : " Free") : "");
    }
    for (u8 string : s.strings) if (string) d.lit |= 1u << (11+string);
    label(d.values[0],relatives[choice(c.value[0],12)]);
    label(d.values[1],manual(c) ? shapes[manual(c)].name : styles[choice(c.value[1],3)]);
    label(d.values[2],positions[choice(c.value[2],5)]);
    label(d.values[3],widths[choice(c.value[3],3)]);
    label(d.values[5],maps[mapping(c)].name);
    const u32 bed = choice(c.shift_value[0],4);
    const char* const songBeds[] = {"Soft","Soft+B","Chord","Full"};
    label(d.values[4],books[choice(c.value[4],4)]);
    if (c.shift) {
        label(d.values[0],harp(c) ? beds[bed] : songBeds[bed]);
        label(d.values[1],octaves[choice(c.shift_value[1],5)]);
        label(d.values[2],touches[choice(c.shift_value[2],3)]);
        label(d.values[3],harp(c) ? (choice(c.shift_value[3],2) ? "On" : "Off") :
                               (choice(c.shift_value[3],2) ? "Solo" : "Double"));
        label(d.values[4],harp(c) ? shapes[manual(c)].name : "-");
    }
    label(d.values[6],brushes[choice(c.value[6],4)]);
    amount_label(d.values[7],c.shift ? humanize(c) : gap_ms(c),c.shift);
}
}
