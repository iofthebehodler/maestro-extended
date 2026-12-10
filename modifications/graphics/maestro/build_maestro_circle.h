// Circular tile renderer, v84 circular revision. Only the tile area is painted.
#include "build_maestro_circle_masks.h"

enum { CIRCLE_SIDE=51, CIRCLE_PIXELS=CIRCLE_SIDE*CIRCLE_SIDE, CIRCLE_SLOTS=24 };
static const int CIRCLE_RADIUS = CIRCLE_SIDE / 2;
// Physical slots (F through E), not display-order indices. Rows 3/4 use the
// rightmost axes of rows 1/2 on BOTH halves, as in the Photoshop reference.
static const short CIRCLE_X[CIRCLE_SLOTS] = {
    32,59,87,114,142,169,197,87,114,142,169,197,
    279,306,334,361,389,416,444,334,361,389,416,444
};
static const unsigned char CIRCLE_Y[CIRCLE_SLOTS] = {
    104,58,104,58,104,58,104,196,150,196,150,196,
    104,58,104,58,104,58,104,196,150,196,150,196
};
// Flat representative colours sampled from the edited reference; labels, dots
// and outlines share the same accent. Preserve the existing family mapping.
static const unsigned short CIRCLE_FILL[7] = {
    OP1F_COLOUR(138,139,138), OP1F_COLOUR(74,122,152), OP1F_COLOUR(161,129,71), OP1F_COLOUR(118,100,140), OP1F_COLOUR(74,130,129), OP1F_COLOUR(83,135,104), OP1F_COLOUR(98,98,102)
};
static const unsigned short CIRCLE_MUTED[7] = {
    OP1F_COLOUR(97,99,100), OP1F_COLOUR(54,87,109), OP1F_COLOUR(113,92,55), OP1F_COLOUR(84,73,102), OP1F_COLOUR(54,94,94), OP1F_COLOUR(60,96,78), OP1F_COLOUR(70,72,76)
};
static const unsigned short CIRCLE_INK[7] = {OP1F_COLOUR(16,19,24), OP1F_COLOUR(16,19,24), OP1F_COLOUR(16,19,24), OP1F_COLOUR(16,19,24), OP1F_COLOUR(16,19,24), OP1F_COLOUR(16,19,24), OP1F_COLOUR(16,19,24)};
// One 44x44 RGB565 tile cache per key. Rebuild only when its state changes;
// blit the finished blocks each display frame (24 calls, no SVG node churn).
static unsigned short circle_pixels[CIRCLE_SLOTS][CIRCLE_PIXELS];
static unsigned int circle_identity[CIRCLE_SLOTS];
static unsigned short circle_style[CIRCLE_SLOTS];
static unsigned char circle_valid[CIRCLE_SLOTS];
static const unsigned short CIRCLE_BG=OP1F_COLOUR(0,0,5);
static inline unsigned short circle_mix(unsigned a,unsigned b,unsigned alpha) {
    unsigned w=alpha+(alpha>>7), iw=256-w;
    return (unsigned short)((((((a>>11)*iw+(b>>11)*w)>>8)&31)<<11)|
        ((((((a>>5)&63)*iw+((b>>5)&63)*w)>>8)&63)<<5)|
        ((((a&31)*iw+(b&31)*w)>>8)&31));
}
static int circle_glyph(char c,int size) {
    if(c>='a' && c<='z' && c!='b') c=(char)(c-'a'+'A');
    int i=0; while(CIRCLE_CHARS[i] && CIRCLE_CHARS[i]!=c) ++i;
    if(!CIRCLE_CHARS[i]) --i;
    if(size<CIRCLE_FONT_MIN) size=CIRCLE_FONT_MIN;
    if(size>CIRCLE_FONT_MAX) size=CIRCLE_FONT_MAX;
    return (size-CIRCLE_FONT_MIN)*(sizeof(CIRCLE_CHARS)-1)+i;
}
static int circle_width(const char* s,int h) {
    int w=0;
    for(int i=0;s[i];++i) w+=CIRCLE_GLYPH_WIDTH[circle_glyph(s[i],h)]-(i?1:0);
    return w;
}
static bool circle_box_fits(int x,int w,int baseline,int h) {
    // Actual masks carry an inset; conservatively keep their bounding box
    // inside the selected (thicker) ring, with an extra pixel of breathing room.
    if(!w) return true;
    const int c = CIRCLE_SIDE / 2;
    int x0=x+1-c,x1=x+w-2-c,y0=baseline-h+1-c,y1=baseline-2-c;
    int dx=x0*x0>x1*x1?x0*x0:x1*x1, dy=y0*y0>y1*y1?y0*y0:y1*y1;
    int limit=(CIRCLE_RADIUS-4)*(CIRCLE_RADIUS-4);
    return dx+dy<=limit;
}
static void circle_word(unsigned short* dst,const char* s,int x,int baseline,int h,unsigned ink) {
    for(int j=0;s[j];++j) {
        int g=circle_glyph(s[j],h), w=CIRCLE_GLYPH_WIDTH[g];
        const unsigned char* mask=CIRCLE_GLYPH_MASK+CIRCLE_GLYPH_OFFSET[g];
        for(int y=0;y<h;++y) for(int k=0;k<w;++k) {
            int xx=x+k, yy=baseline-h+y;
            if(xx>=0 && xx<CIRCLE_SIDE && yy>=0 && yy<CIRCLE_SIDE) {
                int a=mask[y*w+k], at=yy*CIRCLE_SIDE+xx;
                if(a) dst[at]=circle_mix(dst[at],ink,(unsigned)a);
            }
        }
        x+=w-1;
    }
}
static void circle_tile(int slot,const char* root,const char* suffix,unsigned identity,int family,int count,bool muted,bool selected) {
    unsigned style=(unsigned)family|((unsigned)count<<4)|(muted?128u:0u)|(selected?256u:0u);
    if(circle_valid[slot] && circle_identity[slot]==identity && circle_style[slot]==style) return;
    circle_valid[slot]=1; circle_identity[slot]=identity; circle_style[slot]=(unsigned short)style;
    unsigned short* dst=circle_pixels[slot];
    unsigned fill=family==7 ? OP1F_COLOUR(166,168,170) : family==8 ? CIRCLE_FILL[5] : CIRCLE_FILL[family];
    unsigned ink=OP1F_COLOUR(16,19,24);
    if(muted && family<7) fill=CIRCLE_MUTED[family];
    unsigned edge=selected ? OP1F_COLOUR(245,249,250) : fill;
    const unsigned char* inner=selected?CIRCLE_SELECTED_INSIDE:CIRCLE_INSIDE;
    for(int i=0;i<CIRCLE_PIXELS;++i) dst[i]=circle_mix(circle_mix(CIRCLE_BG,edge,CIRCLE_OUTSIDE[i]),fill,inner[i]);
    if(!root[0]) return;
    // Maintain the established root/suffix hierarchy; choose the largest
    // complete label fitting inside the circular chord field, never truncate.
    int rh=CIRCLE_FONT_MAX, sh=14, rw=0, sw=0, best=-1;
    const int room=count?47:47;
    const int baseline=count?32:35;
    for(int r=CIRCLE_FONT_MAX;r>=CIRCLE_FONT_MIN;--r) {
        int a=circle_width(root,r);
        if(!suffix[0]) { if(a<=room && circle_box_fits((CIRCLE_SIDE-a)/2,a,baseline,r)) { rh=r;rw=a;break; } continue; }
        for(int s=14;s>=8;--s) {
            if(s>r) continue;
            int b=circle_width(suffix,s);
            if(a+b>room) continue;
            int x=(CIRCLE_SIDE-a-b)/2;
            if(!circle_box_fits(x,a,baseline,r) || !circle_box_fits(x+a,b,baseline,s)) continue;
            int score=r+3*s;
            if(score>best){best=score;rh=r;sh=s;rw=a;sw=b;}
        }
    }
    // Current notation has at most 2 root characters + 4 suffix characters;
    // the 8-pixel tier fits every such label. Defend against unexpected input.
    if(!rw){rh=8;sh=8;rw=circle_width(root,rh);sw=circle_width(suffix,sh);}
    int x=(CIRCLE_SIDE-rw-sw)/2;
    circle_word(dst,root,x,baseline,rh,ink);
    if(suffix[0]) circle_word(dst,suffix,x+rw,baseline,sh,ink);
    // Larger centered note-count dots, pulled upward toward the label.
    for(int d=0;d<count;++d) {
        int cx2=CIRCLE_SIDE + (2*d-(count-1))*6;
        for(int yy=CIRCLE_SIDE-21;yy<=CIRCLE_SIDE-11;++yy) for(int xx=0;xx<CIRCLE_SIDE;++xx) {
            int dx=2*xx+1-cx2, dy=2*yy+1-(2*(CIRCLE_SIDE-16)+1), q=dx*dx+dy*dy;
            unsigned cover=q<=8?255u:q<=13?190u:q<=20?70u:0u;
            if(cover){int at=yy*CIRCLE_SIDE+xx;dst[at]=circle_mix(dst[at],OP1F_COLOUR(20,20,20),cover);}
        }
    }
}
static void circle_paint(void* canvas) {
    for(int s=0;s<CIRCLE_SLOTS;++s) if(circle_valid[s])
        op1f_paint_block(canvas,CIRCLE_X[s]-CIRCLE_RADIUS,CIRCLE_Y[s]-CIRCLE_RADIUS,CIRCLE_SIDE,CIRCLE_SIDE,circle_pixels[s],CIRCLE_SIDE,CIRCLE_BG);
}
