#pragma once
namespace clay {
V tiger_orange=rgb(0xd48c44),tiger_stripe=rgb(0x8b5a2b),tiger_white=rgb(0xf8f1e6),tiger_black=rgb(0x1a1a1a);
void tiger_head(Stage&d,V center,M R,float f){
 V base=c+R*V{0,0,.1f};
 V ear1=base+R*V{-.2f,.3f,0},ear2=base+R*V{.2f,.3f,0};
 V eye1=base+R*V{-.15f,.1f,.05f},eye2=base+R*V{.15f,.1f,.05f};
 M R1=R*ry(.15f*sinf(f*2)),R2=R*ry(-.15f*sinf(f*2));
 d.globe(EYE,40,28,[&](V q,float u,float v){
  return Vertex{e+g*(q*r),V{.49f+.023f*panic,.305f+.055f*panic,.715f+.05f*inflate},q,g*q};
 });
 // ears
 d.tube(HAIR,3,6,[&](float u){return bez(ear1,ear1+R*V{0,.2f,0},ear2,u);},tiger_stripe,.02f,.008f);
 // nose
 d.tube(CLAY,2,3,[&](float u){return bez(base+R*V{0,0,.1f},base+R*V{0,0,-.1f},base+R*V{0,.2f,-.1f},u);},tiger_black,.03f);
 // whiskers
 for(int w=0;w<4;w++){
  float wx=rnd(w)*1.5f,wy=rnd(w+1)*1.5f;
  d.tube(HAIR,1,2,[&](float u){return base+R*V{wx*cosf(w*2*3.14f/4),wy*sinf(w*2*3.14f/4),-.1f*u};},tiger_black,.01f);
 }
 // mouth
 d.tube(CLAY,4,6,[&](float u){return bez(base+R*V{0,-.1f,0},base+R*V{0,-.3f,0},base+R*V{0,-.5f,0},u);},tiger_black,.04f);
 // body outline - rough tiger shape
 d.grid(CLAY,30,20,[&](float u,float v){
  float x=(u-15)/5f*2*cosf(v*2);
  float y=(v-10)/5f*1.5f*sinf(u*0.3f);
  float z=.3f*sinf(u*0.5f)*cosf(v*1.5f);
  V p{center+R*V{x,y,z}};
  float s=1+.1f*sinf(f*3)*cosf(v*2);
  return Vertex{p,tiger_orange*(1+.05f*s),p};
 },true);
 // stripes
 for(int s=0;s<5;s++){
  float sr=s*1.8f+rnd(s*7)*0.5f;
  d.grid(CLAY,8,12,[&](float u,float v){
   float x=sr*cosf(u*2*3.14f/8+f*0.2f)*sinf(v*2*3.14f/12);
   float y=sr*sinf(u*2*3.14f/8+f*0.2f)*cosf(v*2*3.14f/12);
   float z=sr*0.5f*cosf(u*2*3.14f/8+f*0.2f);
   V p{center+R*V{x+3,y,z}};
   return Vertex{p,tiger_stripe,p};
  },true);
 }
 // tail
 d.tube(HAIR,6,3,[&](float u){return V{center.x+R.x*2+R.y*sinf(u*6),center.y+R.y*2+R.x*cosf(u*6),center.z+.3f*sinf(u*8)};},tiger_stripe,.06f,.01f);
 // legs
 for(int l=0;l<4;l++){
  float len=1.5f+rnd(l*3)*0.3f;
  d.tube(HAIR,2,4,[&](float u){return V{center.x+R.x*len*u,center.y+R.y*len*u,center.z-.2f};},tiger_stripe,.03f);
 }
 // paws
 for(int p=0;p<4;p++){
  d.ell(CLAY,V{center.x+R.x*1.8f+R.y*rnd(p)*0.3f,center.z-.4f},gray(.1f),tiger_black,orient(R.y),8);
 }
 // butterflies around
 for(int b=0;b<8;b++){
  float ba=b*2*3.14f/8+rnd(b*5)*0.3f;
  float br=0.1f+rnd(b*3)*0.05f;
  float bx=center.x+R.x*1.2f*cosf(ba)+R.y*br*sinf(ba);
  float by=center.y+R.y*1.2f*sinf(ba)+R.x*br*cosf(ba);
  float bz=center.z+0.5f+rnd(b*7)*0.3f;
  V pos{bx,by,bz};
  V wing1{pos.x+br*0.05f,pos.y,pos.z};
  V wing2{pos.x-br*0.05f,pos.y,pos.z};
  d.ell(GLAZE,pos,{br,br*0.8f,br},rgb(0xffd77e),{},8);
  d.tube(HAIR,1,3,[&](float u){return bez(wing1,wing1+V{0,0,0.1f},wing2,u);},rgb(0x8b4513),.02f);
 }
}
void tiger_walk(Stage&d,float t){
 float T=t/24;
 // walking leg animation
 float step=T*0.5f;
 float walk=(sinf(step)*0.1f);
 // pose
 d.view({2f,3f,6f},{0,1,0},5f,1f);
 d.sun({-.5f,1f,.3f},{0,1,0},6f);
 d.ground=rgb(0x8b5a2b);d.sky=rgb(0x228b22);
 d.ambient=.2f;d.fill=.15f;d.softness=.1f;
 d.fogColour=rgb(0x111111);d.fogAmount=.3f;d.fogEnd=20f;
 d.zenith=rgb(0x32cd32);d.horizon=rgb(0x9acd32);
 d.vignette=.6f;d.exposure=1.05f;d.bloom=.03f;d.keep=.5f;
 // tiger body
 tiger_head(d,{0,0,0},M::identity(),T);
 // grass
 d.grid(CLAY,50,30,[&](float u,float v){
  float h=.05f+.02f*sinf(u*20+v*15+T*2);
  V p{V{-.5f+.08f*cosf(u*30),h,.2f+.04f*sinf(u*20)}};
  return Vertex{p,rgb(0x228b22)*(1+.02f*sinf(v*10)),p};
 },true);
 // butterflies floating
 for(int b=0;b<6;b++){
  float ba=b*2*3.14f/6+T*0.1f;
  float br=0.08f+rnd(b*3)*0.02f;
  float bx=.8f*cosf(ba)-0.3f;
  float by=.3f+.1f*sinf(ba*2+T*0.5f);
  float bz=.5f;
  V pos{bx,by,bz};
  d.ell(GLAZE,pos,{br,br*0.7f,br},rgb(0xffd77e),{},6);
  d.tube(HAIR,1,2,[&](float u){return bez(pos,pos+V{0,0,0.05f},pos+V{0,0,0.05f},u);},rgb(0x8b4513),.015f);
 }
 // path tracks
 d.grid(CLAY,20,10,[&](float u,float v){
  float t=v*2-1;
  V p{V{-.4f+t*0.1f,0,.1f}};
  return Vertex{p,tiger_stripe,p};
 },true);
}
void tiger_scene(Stage&d){
 tiger_walk(d,d.frame);
}
}