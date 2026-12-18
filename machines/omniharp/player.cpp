#include <opxy/player.hpp>

namespace omniharp {
using namespace opxy;
using namespace opxy::player;

enum Quality { Auto, Maj, Min, Seven, Maj7, Min7, Aug, Dim, Sus4, Add9, DominantFirst, Min9, Six, Min6, Sus2, Min11 };
struct Shape { const char* name; u8 size, interval[4]; };
// Add9 is voiced with the ninth folded into the octave for ordered strings.
const Shape shapes[] = {
    {"Auto",0,{}}, {"Maj",3,{0,4,7}}, {"Min",3,{0,3,7}},
    {"7",4,{0,4,7,10}}, {"Maj7",4,{0,4,7,11}}, {"Min7",4,{0,3,7,10}},
    {"Aug",3,{0,4,8}}, {"Dim",3,{0,3,6}}, {"Sus4",3,{0,5,7}}, {"Add9",4,{0,2,4,7}},
    {"V/3",3,{0,3,8}}, {"madd9",4,{0,2,3,7}},
    {"6",4,{0,4,7,9}}, {"m6",4,{0,3,7,9}}, {"sus2",3,{0,2,7}},
    {"madd11",4,{0,3,5,7}}
};
const char* const names[] = {"C","Db","D","Eb","E","F","Gb","G","Ab","A","Bb","B"};
const char* const styles[] = {"Plain","Rich","Air"};
const char* const positions[] = {"Flow","Root","1st","2nd","3rd"};
const char* const widths[] = {"Close","Open","Wide"};
const char* const relatives[] = {"C/Am","Db/Bbm","D/Bm","Eb/Cm","E/Dbm","F/Dm","Gb/Ebm","G/Em","Ab/Fm","A/Gbm","Bb/Gm","B/Abm"};
const char* const beds[] = {"Mute","Bass","Chord","Full"};
const char* const brushes[] = {"Pick","Up","Down","Alt"};
const char* const speeds[] = {"4ms","12ms","25ms","42ms"};

// One player tick lasts 2500 / bpm_x10 milliseconds. Fall back to the
// original 120 BPM spacing when stock has no valid tempo to publish.
u32 tempo_x10(const Controls& c) {
    return c.bpm_x10 >= 200 && c.bpm_x10 <= 3000 ? c.bpm_x10 : 1200;
}

u32 strum_steps(const Controls& c) {
    const u32 ms[] = {4,12,25,42};
    const u32 tempo = tempo_x10(c);
    const u32 steps = (ms[choice(c.value[7],4)] * tempo + 1250) / 2500;
    return steps ? steps : 1;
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
struct State {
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

struct Chord { i32 base; u32 quality; };

// Two keyboard layouts followed by banks of three four-chord phrases.
// 1 is the major tonic, 6 its relative minor. No clock or hidden cursor.
struct Map { const char* name; const char* degrees; };
const Map maps[] = {
    {"Song",""}, {"Harp",""},
    {"Lift","1564" "6415" "4251"},
    {"Dusk","6451" "6345" "2456"},
    {"Soul","2516" "3625" "4516"},
    {"Home","1451" "1645" "2451"},
    {"Rain","6435" "4265" "3256"},
    {"Glow","4365" "1436" "2351"},
    {"Orbit","1625" "1364" "3251"},
    {"Deep","6256" "4635" "2436"},
    {"Bloom","4156" "5146" "4325"},
    {"Night","6543" "6423" "4536"},
    {"Float","1345" "3241" "6251"},
    {"Drive","5145" "6154" "2565"},
    {"Ease","1425" "1432" "6254"},
    {"Amber","3641" "4263" "2536"},
    {"Wave","4561" "5416" "3254"},
    {"Haze","2463" "4152" "5362"},
    {"BoomBap","6262" "6463" "3626"},
    {"LoFi","4262" "3624" "2425"},
    {"Dilla","2636" "4643" "3632"},
    {"Dust","6326" "4642" "2362"},
    {"Chop","1464" "6134" "1435"},
    {"Trap","6363" "6465" "6163"},
    {"Drill","6636" "6364" "6336"},
    {"Grime","2462" "2432" "6232"},
    {"Dub","1515" "4545" "5154"},
    {"Roots","1414" "4145" "1545"},
    {"Afro","4165" "4651" "1456"},
    {"Amapno","1642" "4162" "6142"},
    {"Garage","2654" "4316" "6235"},
    {"House","4645" "1465" "4565"},
    {"Disco","2514" "4512" "1452"},
    {"Techno","6161" "4141" "6464"},
    {"Neo","4362" "3621" "2513"},
    {"Slow","1362" "4321" "6215"},
    {"RNB","4615" "3216" "2356"},
    {"Gospel","1415" "3614" "4564"},
    {"Church","1462" "2151" "4151"},
    {"Motown","1624" "5415" "2145"},
    {"Funk","2525" "2424" "5451"},
    {"Pocket","2625" "5262" "2142"},
    {"Piano","1356" "2465" "1434"},
    {"Jazz","3652" "2511" "6252"},
    {"Waltz","1215" "1541" "2415"},
    {"Bossa","1426" "2515" "3615"},
    {"Samba","1615" "2521" "1461"},
    {"Quiet","4326" "3262" "6143"},
    {"Velvet","6132" "4625" "2453"},
    {"Late","3265" "2461" "3536"},
    {"Score","1643" "6413" "4351"},
    {"Pines","1463" "4136" "6314"},
    {"Dawn","1514" "1561" "4146"},
    {"Dunes","6564" "3436" "6563"},
    {"Noir","6324" "2365" "6432"},
    {"Ghost","6264" "3634" "4364"},
    {"Stars","1546" "3146" "5164"},
    {"Glass","1214" "2421" "4121"},
    {"Drift","1412" "2124" "6164"},
    {"Cloud","4142" "2146" "4312"},
    {"Shore","1516" "5141" "4161"},
    {"Folk","1542" "4154" "1512"},
    {"Indie","4153" "1641" "5134"},
    {"Dream","4315" "4163" "3612"},
    {"City","1562" "4324" "4531"},
    {"End","1654" "4215" "4511"},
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

Chord chord(const Controls& c, u32 note) {
    if (manual(c)) return {i32(note),manual(c)};
    // Keep the same fingering in every key. C always finds home.
    // Black keys colour the preceding white key. B gives V over its third.
    const u8 table[3][12] = {
        {Maj,Maj7,Min,Min7,Min,Maj,Maj7,Maj,Seven,Min,Min7,DominantFirst},
        {Maj7,Six,Min7,Min6,Min7,Maj7,Six,Seven,Sus4,Min7,Min9,Seven},
        {Add9,Sus2,Min9,Sus4,Min11,Add9,Sus2,Sus4,Sus2,Min11,Sus4,Sus2}
    };
    const u32 pad = (note+144-c.lowest_key)%12;
    const u8 scale[] = {0,2,4,5,7,9,11};
    const u32 map = mapping(c);
    const u32 key = map < 2 ? (pad+5)%12 : scale[maps[map].degrees[pad]-'1'];
    const bool upper = !harp(c) && note >= c.lowest_key+12;
    // Repeated degrees in vamps get a response on alternating steps.
    // Soul favours sevenths, Film adds suspended & added tones.
    const u32 book = choice(c.value[4],4);
    u32 colour = upper ? 1 : 0;
    if (map>=2) {
        if (book==1 && (pad%4==0 || pad%4==2)) colour+=1;
        if (book==3 && (pad%4==0 || pad%4==3)) colour+=2;
        if (book==0 && pad%4>=2 && maps[map].degrees[pad]==maps[map].degrees[pad-2])
            colour+=1;
    }
    const u32 style = (choice(c.value[1],3)+colour)%3;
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

bool press(State& s, const Controls& c, u32 note, u32 velocity, Plan& plan) {
    plan.count = 0;
    const u32 key = note - c.lowest_key;
    if (note >= 128 || key >= 24) return false;
    const u32 brush = choice(c.value[6],4);
    const u32 pace = strum_steps(c);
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
            for (u32 i=0; i<shape.size; ++i)
                add(plan,lift+s.previous[down ? shape.size-1-i : i],level,sweep ? i*pace : 0);
            // Double the lowest chord voice above the highest, never in unison.
            if (!harp(c) && !choice(c.shift_value[3],2)) {
                i32 top = s.previous[0]+12;
                while (top <= s.previous[shape.size-1]) top += 12;
                add(plan,lift+top,(level+1)/2,sweep ? shape.size*pace : 0);
            }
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
                add(plan,pitch,(level*(10-i)+9)/10,plan.count*pace);
            }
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

void display(const State& s, const Controls& c, Display& d) {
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
        *at++ = ' ';
        label(at,maps[map].name);
        while (*at) ++at;
        const u32 pad = root ? (root-1+144-c.lowest_key)%12 : 0;
        *at++ = ' ';
        *at++ = char('A'+pad/4);
        for (u32 i=pad/4*4; i<pad/4*4+4; ++i) {
            *at++ = ' ';
            if (root && i==pad) *at++ = '[';
            *at++ = maps[map].degrees[i];
            if (root && i==pad) *at++ = ']';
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
    label(d.values[7],speeds[choice(c.value[7],4)]);
}
}
