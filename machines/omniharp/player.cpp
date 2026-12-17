#include <opxy/player.hpp>

namespace omniharp {
using namespace opxy;
using namespace opxy::player;

enum Quality { Auto, Maj, Min, Seven, Maj7, Min7, Aug, Dim, Sus4, Add9 };
struct Shape { const char* name; u8 size, interval[4]; };
// Add9 is voiced with the ninth folded into the octave for ordered strings.
const Shape shapes[] = {
    {"Auto",0,{}}, {"Maj",3,{0,4,7}}, {"Min",3,{0,3,7}},
    {"7",4,{0,4,7,10}}, {"Maj7",4,{0,4,7,11}}, {"Min7",4,{0,3,7,10}},
    {"Aug",3,{0,4,8}}, {"Dim",3,{0,3,6}}, {"Sus4",3,{0,5,7}}, {"Add9",4,{0,2,4,7}}
};
const char* const names[] = {"C","Db","D","Eb","E","F","Gb","G","Ab","A","Bb","B"};
const char* const beds[] = {"Mute","Bass","Chord","Full"};
const char* const brushes[] = {"Pick","Up","Down","Alt"};
const char* const speeds[] = {"Snap","Swift","Lazy","Slow"};
const char* const octaves[] = {"-2","-1","0","+1","+2"};
const char* const touches[] = {"Soft","Even","Hard"};

// Index into the ascending chord, rotating before spacing. Open alternates
// voices across octaves. Wide separates the bottom voice from the rest.
// Continue stepwise above the top voice so long sweeps stay in range.
i32 voicing(const Shape& shape, const Controls& c, u32 index) {
    const u32 n = shape.size;
    const u32 spread = choice(c.shift_value[1],3);
    u32 degree = index;
    if (spread == 1) {
        const u8 open3[] = {0,2,4};
        const u8 open4[] = {0,2,5,7};
        if (index < n) degree = n == 3 ? open3[index] : open4[index];
        else degree += n == 3 ? 2 : 4;
    } else if (spread == 2 && index) {
        degree += n;
    }
    degree += choice(c.shift_value[0],4);
    return 12*(degree/n) + shape.interval[degree%n];
}

struct State {
    u8 held[12], count, last; // MIDI note + 1, newest root at the end
    u8 muted[128], strings[128]; // indexed by input note, even after octave shifts
    bool down;
};

u32 quality(const Controls& c, u32 root) {
    const u32 fixed = choice(c.value[0],10);
    if (fixed) return fixed;
    const u8 degrees[] = {Maj,Maj,Min,Maj,Min,Maj,Maj,Maj,Maj,Min,Maj,Dim};
    return degrees[(root + 12 - choice(c.value[4],12)) % 12];
}

u32 selected(const State& s, const Controls& c) {
    if (s.count) return s.held[s.count-1];
    return choice(c.value[7],2) ? s.last : 0;
}

void add(Plan& plan, i32 pitch, u32 velocity, u32 delay) {
    if (pitch < 0 || pitch > 127 || plan.count >= max_tones) return;
    plan.tones[plan.count++] = Tone{u8(pitch),u8(velocity),u16(delay)};
}

bool press(State& s, const Controls& c, u32 note, u32 velocity, Plan& plan) {
    plan.count = 0;
    const u32 key = note - c.lowest_key;
    if (note >= 128 || key >= 24) return false;
    if (key < 12) {
        for (u32 i=0; i<s.count; ++i) if (s.held[i] == note+1) return true;
        if (s.count == 12) return false;
        s.last = u8(note+1);
        s.held[s.count++] = s.last;
        const u32 bed = choice(c.value[1],4);
        const Shape& shape = shapes[quality(c,note)];
        const u32 level = (velocity*3+3)/4;
        if (bed == 1 || bed == 3) add(plan,i32(note)-12,level,0);
        if (bed >= 2)
            for (u32 i=0; i<shape.size; ++i) add(plan,i32(note)+voicing(shape,c,i),level,0);
    } else {
        const u32 root = selected(s,c);
        if (root) {
            s.strings[note] = u8(key-11);
            const Shape& shape = shapes[quality(c,root-1)];
            const i32 base = i32(root)-1 + 12*(i32(choice(c.value[5],5))-1);
            const u32 brush = choice(c.value[2],4);
            const bool down = brush == 2 || (brush == 3 && s.down);
            if (brush == 3) s.down = !s.down;
            const u32 delays[] = {2,6,12,20};
            const u32 pace = delays[choice(c.value[3],4)];
            const u32 touch = choice(c.value[6],3);
            const u32 level = touch == 0 ? (velocity*2+2)/3 :
                              touch == 2 ? (velocity+128)/2 : velocity;
            for (u32 i=0; i<(brush ? shape.size : 1u); ++i) {
                const i32 index = i32(key)-12 + (down ? -i32(i) : i32(i));
                if (index < 0 || index >= 12) break;
                const i32 pitch = base + voicing(shape,c,u32(index));
                add(plan,pitch,(level*(10-i)+9)/10,plan.count*pace);
            }
        }
    }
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
        d.lit = 1u << ((root-1+12-c.lowest_key%12)%12);
        const char* name = names[(root-1)%12];
        label(d.text,name);
        label(d.text+(name[1] ? 2 : 1),shapes[quality(c,root-1)].name);
    } else label(d.text,"Pick root");
    if (c.shift) {
        const char* const positions[] = {"Root ", "1st ", "2nd ", "3rd "};
        const char* const widths[] = {"Close", "Open", "Wide"};
        const u32 inv = choice(c.shift_value[0],4);
        const bool octave = inv == 3 && root && shapes[quality(c,root-1)].size == 3;
        label(d.text,octave ? "Oct " : positions[inv]);
        label(d.text+(inv ? 4 : 5),widths[choice(c.shift_value[1],3)]);
    }
    for (u8 string : s.strings) if (string) d.lit |= 1u << (11+string);
    label(d.values[0],shapes[choice(c.value[0],10)].name);
    label(d.values[1],beds[choice(c.value[1],4)]);
    label(d.values[2],brushes[choice(c.value[2],4)]);
    label(d.values[3],speeds[choice(c.value[3],4)]);
    label(d.values[4],names[choice(c.value[4],12)]);
    label(d.values[5],octaves[choice(c.value[5],5)]);
    label(d.values[6],touches[choice(c.value[6],3)]);
    label(d.values[7],choice(c.value[7],2) ? "On" : "Off");
}
}
