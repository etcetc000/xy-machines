#include "display.h"
namespace omniharp {
void display_reset(DisplayState& d) {
    d.header.reset();
    d.strike = 0;
    d.age = 800;
}

void display(DisplayState& d, const State& s, const Controls& c,
             const opxy::draw::Input& input, Frame& f) {
    using namespace opxy::draw;
    opxy::player::Display info{};
    display(s,c,info);
    const char* const normal[] = {"key","mood","shape","space","map","book","brush","speed"};
    const char* const extra[] = {"body","oct","touch",harp(c)?"hold":"top",
                                 harp(c)?"shape":"","","",""};
    if (c.shift) for (u32 i=5;i<8;++i) info.values[i][0]=0;
    page_header(d.header,input,f,c.shift ? extra : normal,info.values,4);

    // Keep each caption inside its 60 px half-column, including long bank names.
    for (u32 slot=4; slot<=12; slot+=8) for (u32 col=0; col<4; ++col) {
        Text& t=f.texts[slot+col];
        i32 width=0;
        for (u32 j=0; t.chars[j]; ++j) {
            const char ch=t.chars[j];
            width += ch=='i'||ch=='l'||ch=='/' ? 6 :
                     ch=='M'||ch=='W'||ch=='m'||ch=='w' ? 18 :
                     ch>='A'&&ch<='Z' ? 15 : 12;
        }
        if (width>54) t.scale=t.scale*54/width;
    }
    const u32 root = selected(s,c);
    const u32 map = mapping(c);
    const u32 pad = root ? (root-1+144-c.lowest_key)%12 : 0;
    const u32 group = pad/4*4;
    char title[16] = {};
    if (root) {
        Controls plain = c;
        plain.shift = 0;
        if (c.shift) display(s,plain,info);
        for (u32 i=0; i<15 && info.text[i] && info.text[i]!=' '; ++i) title[i]=info.text[i];
    } else label(title,names[choice(c.value[0],12)]);
    u32 count=0;
    while(title[count]) ++count;
    text(f,16,14*unit,97*unit,count>7 ? 630 : count>5 ? 795 : unit,title);
    char phrase[12]={};
    label(phrase,maps[map].name);
    if (map>=2) {
        u32 i=0;
        while(phrase[i]) ++i;
        phrase[i++]=' ';
        phrase[i]=char('A'+pad/4);
    }
    text(f,17,15*unit,132*unit,unit,phrase);
    for (u32 i=0;i<4;++i) {
        char number[2]={map>=2 ? maps[map].degrees[group+i] : ' ',0};
        const char* tone = i<s.voices ? names[(s.previous[i]+144)%12] : "";
        text(f,18+i,(14+30*i)*unit,169*unit,unit,map>=2 ? number : tone);
    }
    place(f,16,(map>=2 ? 19+30*i32(pad%4) : -40)*unit,184*unit,unit,0,keep);

    // Time since the last note plan. Amplitude decays to exactly zero.
    // The string order is the emitted order, including downward sweeps.
    if (s.strike!=d.strike) { d.strike=s.strike; d.age=0; }
    else if (d.age<800) d.age+=clamp(input.elapsed,0,80);
    const u32 n=s.sounding<4?s.sounding:4;
    const i32 wave[]={0,4,7,8,7,4,0,-4,-7,-8,-7,-4};
    const i32 bow[]={0,5,8,9,8,5,0};
    for (u32 i=0;i<4;++i) {
        const i32 string = (s.played[i]+24-4)%24;
        const i32 x=166+12*string, y=128+string;
        const i32 lag[] = {4,12,25,42};
        const i32 delay = choice(c.value[6],4) ? lag[choice(c.value[7],4)] : 0;
        const i32 age=d.age-i32(i)*delay;
        const bool active=i<n && age>=0;
        const i32 left=active && age<520 && !input.reduced_motion ? 520-age : 0;
        const i32 amp=left ? wave[((age/13)+3+i*5)%12]*left*(s.strength+32)/5600 : 0;
        auto& line=f.paths[i];
        line.key=u32(amp+200);
        const i32 h=62-string;
        for (i32 j=0;j<7;++j) {
            const i32 bend=amp*bow[j]*10;
            const i32 height=(j-3)*h*unit/3;
            line.points[j]={bend-600,height};
            line.points[13-j]={bend+600,height};
        }
        const bool show=active && (left || s.count || (harp(c) && input.held_notes && input.held_notes<=128));
        place(f,i,(show?x:-40)*unit,y*unit,unit,0,keep);
        place(f,12+i,(show?x:-40)*unit,(y+h-2)*unit,unit+left,0,keep);
    }
}
}
