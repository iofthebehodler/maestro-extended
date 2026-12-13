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
// Flat representative colours sampled from the edited reference; labels
// and outlines share the same accent. Preserve the existing family mapping.
static const unsigned short CIRCLE_FILL[7] = {
    OP1F_COLOUR(138,139,138), OP1F_COLOUR(74,122,152), OP1F_COLOUR(161,129,71), OP1F_COLOUR(118,100,140), OP1F_COLOUR(74,130,129), OP1F_COLOUR(83,135,104), OP1F_COLOUR(98,98,102)
};
static const unsigned short CIRCLE_MUTED[7] = {
    OP1F_COLOUR(97,99,100), OP1F_COLOUR(54,87,109), OP1F_COLOUR(113,92,55), OP1F_COLOUR(84,73,102), OP1F_COLOUR(54,94,94), OP1F_COLOUR(60,96,78), OP1F_COLOUR(70,72,76)
};
static const unsigned short CIRCLE_INK[7] = {OP1F_COLOUR(16,19,24), OP1F_COLOUR(16,19,24), OP1F_COLOUR(16,19,24), OP1F_COLOUR(16,19,24), OP1F_COLOUR(16,19,24), OP1F_COLOUR(16,19,24), OP1F_COLOUR(16,19,24)};
// One 51x51 RGB565 tile cache per key. Rebuild only when its state changes;
// blit the finished blocks each display frame (24 tile calls and one board call, no SVG node churn).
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
    int i=0; while(CIRCLE_CHARS[i] && CIRCLE_CHARS[i]!=c) ++i;
    if(!CIRCLE_CHARS[i]) { i=0; while(CIRCLE_CHARS[i]!='?') ++i; }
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
static void bitmap_word(unsigned short* dst,int width,int height,const char* s,int x,int baseline,int h,unsigned ink) {
    for(int j=0;s[j];++j) {
        int g=circle_glyph(s[j],h), w=CIRCLE_GLYPH_WIDTH[g];
        const unsigned char* mask=CIRCLE_GLYPH_MASK+CIRCLE_GLYPH_OFFSET[g];
        for(int y=0;y<h;++y) for(int k=0;k<w;++k) {
            int xx=x+k, yy=baseline-h+y;
            if(xx>=0 && xx<width && yy>=0 && yy<height) {
                int a=mask[y*w+k], at=yy*width+xx;
                if(a) dst[at]=circle_mix(dst[at],ink,(unsigned)a);
            }
        }
        x+=w-1;
    }
}
static void circle_word(unsigned short* dst,const char* s,int x,int baseline,int h,unsigned ink) {
    bitmap_word(dst,CIRCLE_SIDE,CIRCLE_SIDE,s,x,baseline,h,ink);
}
static void label_join(char* out,const char* root,const char* suffix) {
    int n=0; while(*root && n<15) out[n++]=*root++;
    while(*suffix && n<15) out[n++]=*suffix++;
    out[n]=0;
}
struct CircleLayout { char top[16], bottom[16]; int h, baseline, bottom_baseline; };
static CircleLayout circle_layout(const char* root,const char* suffix,bool chord) {
    CircleLayout best={}; label_join(best.top,root,suffix);
    // Melody/root-selection tiles keep the original size and vertical placement.
    // Optical normalization: short chord names should not dominate the grid.
    // Keep the existing fit limits for longer names and melody/root tiles.
    int length=0; while(best.top[length]) ++length;
    // Plain dominant sevenths only: a modest optical reduction.
    const bool plain_seventh=chord && suffix[0]=='7' && suffix[1]==0;
    const int maximum=plain_seventh ? 17 : (chord && length>3 ? 22 : 19);
    for(int h=maximum;h>=CIRCLE_FONT_MIN;--h) {
        int w=circle_width(best.top,h), base=chord?(CIRCLE_SIDE+h)/2:35;
        if(circle_box_fits((CIRCLE_SIDE-w)/2,w,base,h)) { best.h=h; best.baseline=base; break; }
    }
    // Suspended and added-ninth names can stack at a musical suffix boundary.
    // Keep a legible single line by default.
    bool force_stack=false;
    for(int k=0; suffix[k]; ++k)
        if(suffix[k]=='s' && suffix[k+1]=='u' && suffix[k+2]=='s' && suffix[k+3]=='2') force_stack=chord;
    if(chord && (best.h<14 || force_stack)) {
        int cut=0;
        while(best.top[cut] && !(best.top[cut]=='s' && best.top[cut+1]=='u' && best.top[cut+2]=='s')) ++cut;
        // If there is no suspended suffix, split just before add9, retaining
        // the root and any minor/diminished/augmented quality on the first line.
        if(!best.top[cut]) {
            cut=0;
            while(best.top[cut] && !(best.top[cut]=='a' && best.top[cut+1]=='d' && best.top[cut+2]=='d' && best.top[cut+3]=='9')) ++cut;
        }
        if(best.top[cut] && cut>0) {
            char full[16];label_join(full,root,suffix);
            for(int attempt=0;attempt<2;++attempt) {
                int split=cut;
                if(attempt) {
                    if(full[cut]!='s' || full[cut+3]!='a') break;
                    split+=3;
                }
                CircleLayout candidate={};
                for(int i=0;i<split;++i) candidate.top[i]=full[i];
                for(int i=split;full[i];++i) candidate.bottom[i-split]=full[i];
                for(int h=19;h> (force_stack ? 0 : best.h) && h>=CIRCLE_FONT_MIN;--h) {
                    int a=circle_width(candidate.top,h),b=circle_width(candidate.bottom,h);
                    int b1=CIRCLE_SIDE/2-1,b2=b1+h+2;
                    if(circle_box_fits((CIRCLE_SIDE-a)/2,a,b1,h) && circle_box_fits((CIRCLE_SIDE-b)/2,b,b2,h)) {
                        candidate.h=h;candidate.baseline=b1;candidate.bottom_baseline=b2;best=candidate;break;
                    }
                }
            }
        }
    }
    if(!best.h){best.h=CIRCLE_FONT_MIN;best.baseline=(CIRCLE_SIDE+best.h)/2;}
    return best;
}
// Center readout uses the same case-sensitive glyphs, while the native SVG
// retains its original centered note-count dots below the label.
enum { BOARD_W=84, BOARD_H=30, BOARD_X=222, BOARD_Y=140 };
static unsigned short board_pixels[BOARD_W*BOARD_H];
static unsigned board_identity;
static bool board_valid;
static void board_label(const char* root,const char* suffix,unsigned identity) {
    if(board_valid && board_identity==identity) return;
    board_valid=true;board_identity=identity;
    for(int i=0;i<BOARD_W*BOARD_H;++i)board_pixels[i]=CIRCLE_BG;
    if(!root[0]) return;
    char label[16];label_join(label,root,suffix);
    int h=CIRCLE_FONT_MAX,w=circle_width(label,h);
    while(h>CIRCLE_FONT_MIN && w>BOARD_W-4){--h;w=circle_width(label,h);}
    bitmap_word(board_pixels,BOARD_W,BOARD_H,label,(BOARD_W-w)/2,(BOARD_H+h)/2,h,OP1F_COLOUR(131,201,242));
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
    const CircleLayout layout=circle_layout(root,suffix,count>0);
    int w=circle_width(layout.top,layout.h);
    circle_word(dst,layout.top,(CIRCLE_SIDE-w)/2,layout.baseline,layout.h,ink);
    if(layout.bottom[0]) {
        w=circle_width(layout.bottom,layout.h);
        circle_word(dst,layout.bottom,(CIRCLE_SIDE-w)/2,layout.bottom_baseline,layout.h,ink);
    }
    // Tile note-count dots intentionally removed. The board retains its dots.
}
static void circle_paint(void* canvas) {
    if(board_valid) op1f_paint_block(canvas,BOARD_X,BOARD_Y,BOARD_W,BOARD_H,board_pixels,BOARD_W,CIRCLE_BG);
    for(int s=0;s<CIRCLE_SLOTS;++s) if(circle_valid[s])
        op1f_paint_block(canvas,CIRCLE_X[s]-CIRCLE_RADIUS,CIRCLE_Y[s]-CIRCLE_RADIUS,CIRCLE_SIDE,CIRCLE_SIDE,circle_pixels[s],CIRCLE_SIDE,CIRCLE_BG);
}
