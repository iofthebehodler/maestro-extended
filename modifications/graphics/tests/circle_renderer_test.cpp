#include <cstdio>
#include <cstring>
#include <cassert>
#define OP1F_COLOUR(r,g,b) ((((unsigned)(r)&0xf8u)<<8)|(((unsigned)(g)&0xfcu)<<3)|(((unsigned)(b)&0xffu)>>3))
static unsigned short screen[224][480];
static int calls;
static void op1f_paint_block(void*,int x,int y,int w,int h,const unsigned short* pixels,int stride,int key) {
    assert(x>=0 && y>=0 && x+w<=480 && y+h<=224 && stride==w && key==OP1F_COLOUR(0,0,5));
    for(int j=0;j<h;++j) for(int i=0;i<w;++i) if(pixels[j*stride+i]!=key) screen[y+j][x+i]=pixels[j*stride+i];
    ++calls;
}
#include "../maestro/build_maestro_circle.h"
#include "../maestro/build_maestro_notation.h"
int main(){
    for(int family=0;family<=8;++family){
        circle_tile(0,"","",999,family,0,false,false);
        assert(circle_pixels[0][25*51+25]==(family==7?OP1F_COLOUR(166,168,170):family==8?CIRCLE_FILL[5]:CIRCLE_FILL[family]));
    }
    const char* roots[]={"C","C#","Db","D","D#","Eb","E","E#","Fb","F","F#","Gb","G","G#","Ab","A","A#","Bb","B","B#","Cb"};
    int tested=0,stacked=0,min=99,sus_min=99;
    for(int h=CIRCLE_FONT_MIN;h<=CIRCLE_FONT_MAX;++h) for(const char* c=CIRCLE_CHARS;*c;++c){
        int g=circle_glyph(*c,h);
        assert(g>=0 && g<(int)sizeof(CIRCLE_GLYPH_WIDTH));
        assert(CIRCLE_GLYPH_OFFSET[g]+h*CIRCLE_GLYPH_WIDTH[g]<=sizeof(CIRCLE_GLYPH_MASK));
    }
    for(auto root:roots) for(auto& quality:MAESTRO_DISPLAY_SUFFIX) for(auto suffix:quality){
        for(const char* c=suffix;*c;++c) assert(strchr(CIRCLE_CHARS,*c));
        auto l=circle_layout(root,suffix,true);int w=circle_width(l.top,l.h);
        assert(circle_box_fits((51-w)/2,w,l.baseline,l.h));
        char joined[32];snprintf(joined,sizeof joined,"%s%s",l.top,l.bottom);
        char expected[32];snprintf(expected,sizeof expected,"%s%s",root,suffix);assert(!strcmp(joined,expected));
        if(strlen(expected)<=3) assert(l.h<=19);
        if(!strcmp(suffix,"7")) assert(l.h==17 && !l.bottom[0]);
        if(strstr(suffix,"sus2")) assert(!strcmp(l.bottom,"sus2"));
        if(l.bottom[0]){++stacked;assert(strstr(suffix,"sus") || strstr(suffix,"add9"));w=circle_width(l.bottom,l.h);assert(circle_box_fits((51-w)/2,w,l.bottom_baseline,l.h));assert(l.bottom_baseline-l.h>=l.baseline);}
        if(l.h<min)min=l.h;
        if(strstr(suffix,"sus")&&l.h<sus_min)sus_min=l.h;
        circle_tile(0,root,suffix,++tested,0,7,false,true);
        unsigned short saved[CIRCLE_PIXELS];memcpy(saved,circle_pixels[0],sizeof saved);
        circle_tile(0,root,suffix,tested,0,3,false,true);assert(!memcmp(saved,circle_pixels[0],sizeof saved));
        board_label(root,suffix,tested);
        for(int h=CIRCLE_FONT_MAX;h>=CIRCLE_FONT_MIN;--h) if(circle_width(expected,h)<=BOARD_W-4)break;else assert(h>CIRCLE_FONT_MIN);
    }
    const auto added= circle_layout("Ab","madd9",true);
    assert(!strcmp(added.top,"Abm") && !strcmp(added.bottom,"add9") && added.h>8);
    printf("Abmadd9: %s / %s at %d px\n",added.top,added.bottom,added.h);
    printf("%d complete chord labels fit; %d stacked; minimum tier %d; suspended minimum %d\n",tested,stacked,min,sus_min);
    const char* roots24[]={"Bb","Bb","Eb","Ab","A","D","D","G","G","C","Gb","F", "Bb","C","D","Db","F","Fb","A","Bb","G","D","Ab","F"};
    const char* suf24[]={"M7","9","M7","","@7","9sus","7","m9","7","m9","M7","13sus","m7","sus2","o","madd9","","M7","7","o7","m","7#5","M7sus2","susadd9"};
    int families[]={0,2,0,0,3,4,2,1,2,1,0,4,1,4,3,1,0,0,2,3,1,2,4,4};
    for(int s=0;s<24;++s)circle_tile(s,roots24[s],suf24[s],100000+s,families[s],4,false,s==0);
    board_label("Bb","M7",100000);circle_paint(nullptr);assert(calls==25);
    for(int i=0;i<24;++i)for(int j=i+1;j<24;++j){int dx=CIRCLE_X[i]-CIRCLE_X[j],dy=CIRCLE_Y[i]-CIRCLE_Y[j];assert(dx*dx+dy*dy>=51*51);}
    // Native dot rows are not rendered by this host mock. Approximate four for preview only.
    for(int d=0;d<4;++d)for(int y=175;y<=179;++y)for(int x=0;x<480;++x){int dx=2*x-(2*264+(2*d-3)*9),dy=2*(y-177);if(dx*dx+dy*dy<=16)screen[y][x]=OP1F_COLOUR(131,201,242);}
    FILE* f=fopen("circle126-preview.ppm","wb");fprintf(f,"P6\n480 224\n255\n");
    for(auto& row:screen)for(auto p:row){unsigned char rgb[3]={(unsigned char)(((p>>11)&31)*255/31),(unsigned char)(((p>>5)&63)*255/63),(unsigned char)((p&31)*255/31)};fwrite(rgb,1,3,f);}
    fclose(f);
    puts("24 non-overlapping tiles, board, dot-free tile cache and glyph bounds passed");
}
