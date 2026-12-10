#include <cstdio>
#include <cstring>
#include <cassert>
#define OP1F_COLOUR(r,g,b) ((((unsigned)(r)&0xf8u)<<8)|(((unsigned)(g)&0xfcu)<<3)|(((unsigned)(b)&0xffu)>>3))
static unsigned short screen[224][480];
static int calls;
static void op1f_paint_block(void*,int x,int y,int w,int h,const unsigned short* pixels,int stride,int key) {
    assert(x>=0 && y>=0 && x+w<=480 && y+h<=224);
    assert(w==51 && h==51 && stride==51 && key==OP1F_COLOUR(0,0,5));
    for(int j=0;j<h;++j) for(int i=0;i<w;++i) if(pixels[j*stride+i]!=key) screen[y+j][x+i]=pixels[j*stride+i];
    ++calls;
}
#include "../maestro/build_maestro_circle.h"
int main(){
    for(int family=0;family<7;++family){
        circle_tile(0,"","",999,family,0,false,false);
        assert(circle_pixels[0][25*51+25]==CIRCLE_FILL[family]);
    }
    circle_tile(0,"","",999,7,0,false,false);
    assert(circle_pixels[0][25*51+25]==OP1F_COLOUR(166,168,170));
    circle_tile(0,"","",999,8,0,false,false);
    assert(circle_pixels[0][25*51+25]==CIRCLE_FILL[5]);
    circle_tile(0,"","",999,0,0,false,false);
    assert(circle_pixels[0][25*51+25]==CIRCLE_FILL[0]);

    // Verify all existing quality/extension suffixes at each chromatic spelling.
    const char* roots[]={"C","C#","Db","D","D#","Eb","E","E#","Fb","F","F#","Gb","G","G#","Ab","A","A#","Bb","B","B#","Cb"};
    const char* suffixes[]={"","6","7","J7","9","A9","11","13","M","M6","M7","MJ7","M9","MA9","M11","M13","D","D7","HD7","DJ7","HD9","DA9","D11","D13","+","+6","+7","+J7","+9","+A9","+11","+13","S2","S26","S27","S2J7","S211","S213","S4","S46","S47","S4J7","S49","S4A9","S413"};
    int tested=0;
    for(int h=CIRCLE_FONT_MIN;h<=CIRCLE_FONT_MAX;++h) for(const char* c=CIRCLE_CHARS;*c;++c){
        int g=circle_glyph(*c,h);
        assert(g>=0 && g<(int)sizeof(CIRCLE_GLYPH_WIDTH));
        assert(CIRCLE_GLYPH_OFFSET[g]+h*CIRCLE_GLYPH_WIDTH[g]<=sizeof(CIRCLE_GLYPH_MASK));
    }
    for(auto root:roots) for(auto suffix:suffixes){
        bool fits=false;
        for(int r=19;r>=8;--r){int a=circle_width(root,r);if(!*suffix){fits|=a<=46 && circle_box_fits((51-a)/2,a,31,r);continue;}
            for(int s=14;s>=8;--s){if(s>r)continue;int b=circle_width(suffix,s),x=(51-a-b)/2;
                fits|=a+b<=46 && circle_box_fits(x,a,31,r)&&circle_box_fits(x+a,b,31,s);
            }}
        if(!fits){fprintf(stderr,"no fit: %s%s\n",root,suffix);return 1;}
        circle_tile(0,root,suffix,++tested,0,7,false,true);
    }
    printf("%d complete chord labels fit\n",tested);
    // Synthetic fixture for rendering only; no preset or library data.
    const char* roots24[]={"C","Db","D","Eb","E","F","Gb","G","Ab","A","Bb","B",
                           "C","Db","D","Eb","E","F","Gb","G","Ab","A","Bb","B"};
    const char* suf24[]={"","M","7","J7","D","S2","S4","13","M11","A9","HD7","6",
                         "","","","","","","","","","","",""};
    int families[]={0,1,2,0,3,4,4,2,1,0,3,0,7,8,1,0,8,1,0,8,1,0,8,1};
    int counts[]={3,3,4,4,3,3,3,7,6,4,4,4};
    for(int s=0;s<24;++s)circle_tile(s,roots24[s],suf24[s],100000+s,families[s],s<12?counts[s]:0,false,s==0);
    circle_paint(nullptr);assert(calls==24);
    for(int i=0;i<24;++i)for(int j=i+1;j<24;++j) {
        int dx=CIRCLE_X[i]-CIRCLE_X[j],dy=CIRCLE_Y[i]-CIRCLE_Y[j];assert(dx*dx+dy*dy>=51*51);
    }
    FILE* f=fopen("circle84-preview.ppm","wb");fprintf(f,"P6\n480 224\n255\n");
    for(auto& row:screen)for(auto p:row){unsigned char rgb[3]={(unsigned char)(((p>>11)&31)*255/31),(unsigned char)(((p>>5)&63)*255/63),(unsigned char)((p&31)*255/31)};fwrite(rgb,1,3,f);}
    fclose(f);
    puts("24 non-overlapping circles; successful paint-block test");
}
