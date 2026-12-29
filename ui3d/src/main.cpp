// Phase 4: chassis + panel albedo + legacy buttons/LEDs + volume knob.
// GL 3.3 / 8600 GS (NdotL + emissive). Hit testing remains RmlUi 2D.
#include <cstdio>
#include <cmath>
#include <cstdint>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>

#include <glad/glad.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

static const float W=612.f,H=187.f,KX=126.f,KY=38.f,KR=14.f;
struct V{float p[3],n[3],uv[2];};

struct Ctrl{const char* id; float x,y,w,h; int led;};

static const Ctrl kLegacy[]={
  {"btAll",420,14,15,15,0},{"btMute",420,40,15,15,0},{"btSc55Map",420,66,15,15,0},{"btSc88Map",420,92,15,15,0},
  {"btPreview",116,78,20,20,0},
  {"btUserInst",311,166,27,9,0},{"btSelect",339,166,27,9,0},
  {"btPartL",472,14,13,13,0},{"btPartR",500,14,13,13,0},
  {"btInstL",538,17,27,9,0},{"btInstR",566,17,27,9,0},
  {"btLevelL",465,43,27,9,0},{"btLevelR",493,43,27,9,0},
  {"btPanL",538,43,27,9,0},{"btPanR",566,43,27,9,0},
  {"btReverbL",465,69,27,9,0},{"btReverbR",493,69,27,9,0},
  {"btChorusL",538,69,27,9,0},{"btChorusR",566,69,27,9,0},
  {"btKeyShiftL",465,95,27,9,0},{"btKeyShiftR",493,95,27,9,0},
  {"btMidiChL",538,95,27,9,0},{"btMidiChR",566,95,27,9,0},
  {"btVibRateL",392,166,27,9,0},{"btVibRateR",420,166,27,9,0},
  {"btVibDepthL",465,166,27,9,0},{"btVibDepthR",493,166,27,9,0},
  {"btVibDelayL",538,166,27,9,0},{"btVibDelayR",566,166,27,9,0},
  {"ledSelectBottom",378.25f,132,8.35f,8,1},{"ledSelectMiddle",378.25f,143,8.35f,8,1},{"ledSelectTop",378.25f,154,8.35f,8,1},
  {"ledEfx",287.5f,165.5f,9,9,1},
};
static const int kLegacyN=(int)(sizeof(kLegacy)/sizeof(kLegacy[0]));

static std::string slurp(const char* p){std::ifstream f(p);if(!f)return{};std::ostringstream o;o<<f.rdbuf();return o.str();}
static GLuint sh(GLenum t,const char*s){GLuint x=glCreateShader(t);glShaderSource(x,1,&s,0);glCompileShader(x);GLint ok=0;glGetShaderiv(x,GL_COMPILE_STATUS,&ok);if(!ok){char l[512];glGetShaderInfoLog(x,512,0,l);std::fprintf(stderr,"%s\n",l);}return x;}
static GLuint mkprog(const char*vs,const char*fs){GLuint p=glCreateProgram();GLuint a=sh(GL_VERTEX_SHADER,vs),b=sh(GL_FRAGMENT_SHADER,fs);glAttachShader(p,a);glAttachShader(p,b);glLinkProgram(p);glDeleteShader(a);glDeleteShader(b);return p;}

static void quadUV(std::vector<V>&v,std::vector<unsigned>&ix,float x0,float y0,float x1,float y1,float z,
                   float nx,float ny,float nz,float u0,float v0,float u1,float v1){
  unsigned b=(unsigned)v.size();
  v.push_back({{x0,y0,z},{nx,ny,nz},{u0,v0}});v.push_back({{x1,y0,z},{nx,ny,nz},{u1,v0}});
  v.push_back({{x1,y1,z},{nx,ny,nz},{u1,v1}});v.push_back({{x0,y1,z},{nx,ny,nz},{u0,v1}});
  ix.push_back(b);ix.push_back(b+1);ix.push_back(b+2);ix.push_back(b);ix.push_back(b+2);ix.push_back(b+3);
}
static void chassis(std::vector<V>&v,std::vector<unsigned>&ix,float d){
  quadUV(v,ix,0,0,W,H,0,0,0,1,0,0,1,1);
  quadUV(v,ix,0,0,W,H,-d,0,0,-1,0,0,1,1);
  auto side=[&](float x0,float y0,float x1,float y1,float nx,float ny){
    unsigned b=(unsigned)v.size();
    v.push_back({{x0,y0,0},{nx,ny,0},{0,0}});v.push_back({{x1,y1,0},{nx,ny,0},{1,0}});
    v.push_back({{x1,y1,-d},{nx,ny,0},{1,1}});v.push_back({{x0,y0,-d},{nx,ny,0},{0,1}});
    ix.push_back(b);ix.push_back(b+1);ix.push_back(b+2);ix.push_back(b);ix.push_back(b+2);ix.push_back(b+3);
  };
  side(0,0,0,H,-1,0);side(W,0,W,H,1,0);side(0,0,W,0,0,-1);side(0,H,W,H,0,1);
}
static void cyl(std::vector<V>&v,std::vector<unsigned>&ix,float cx,float cy,float r,int seg){
  unsigned base=(unsigned)v.size();
  v.push_back({{cx,cy,3},{0,0,1},{.5f,.5f}});v.push_back({{cx,cy,-10},{0,0,-1},{.5f,.5f}});
  for(int i=0;i<=seg;i++){float a=i/(float)seg*6.2831853f;float c=std::cos(a),s=std::sin(a);
    v.push_back({{cx+c*r,cy+s*r,3},{c,s,.2f},{i/(float)seg,0}});
    v.push_back({{cx+c*r,cy+s*r,-10},{c,s,-.2f},{i/(float)seg,1}});}
  for(int i=0;i<seg;i++){unsigned i0=base+2+i*2,i1=base+2+(i+1)*2;
    ix.push_back(i0);ix.push_back(i1);ix.push_back(i1+1);ix.push_back(i0);ix.push_back(i1+1);ix.push_back(i0+1);
    ix.push_back(base);ix.push_back(i0);ix.push_back(i1);ix.push_back(base+1);ix.push_back(i1+1);ix.push_back(i0+1);}
}
static void raised(std::vector<V>&v,std::vector<unsigned>&ix,float x,float y,float w,float h,float z){
  float u0=x/W,v0=y/H,u1=(x+w)/W,v1=(y+h)/H;
  quadUV(v,ix,x,y,x+w,y+h,z,0,0,1,u0,v0,u1,v1);
}

static GLuint loadRaw(const char* path,int*outW,int*outH){
  std::ifstream f(path,std::ios::binary);if(!f)return 0;
  std::string magic;int tw=0,th=0;f>>magic>>tw>>th;if(magic!="RAW3"||tw<=0||th<=0)return 0;
  f.get();
  std::vector<unsigned char> rgb((size_t)tw*th*3);f.read((char*)rgb.data(),(std::streamsize)rgb.size());
  if(!f)return 0;
  std::vector<unsigned char> rgba((size_t)tw*th*4);
  for(int i=0;i<tw*th;i++){rgba[i*4]=rgb[i*3];rgba[i*4+1]=rgb[i*3+1];rgba[i*4+2]=rgb[i*3+2];rgba[i*4+3]=255;}
  GLuint t;glGenTextures(1,&t);glBindTexture(GL_TEXTURE_2D,t);
  glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA8,tw,th,0,GL_RGBA,GL_UNSIGNED_BYTE,rgba.data());
  glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
  if(outW)*outW=tw;if(outH)*outH=th;return t;
}
static GLuint procTex(){
  const int TW=256,TH=64;std::vector<unsigned char> p(TW*TH*4);
  for(int y=0;y<TH;y++)for(int x=0;x<TW;x++){int i=(y*TW+x)*4;unsigned char g=(unsigned char)(28+(x+y)%7);
    p[i]=g;p[i+1]=g+2;p[i+2]=g+4;p[i+3]=255;}
  GLuint t;glGenTextures(1,&t);glBindTexture(GL_TEXTURE_2D,t);
  glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA8,TW,TH,0,GL_RGBA,GL_UNSIGNED_BYTE,p.data());
  glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);return t;
}

int main(int argc,char**argv){
  bool headless=false;const char* panelRaw=nullptr;
  for(int i=1;i<argc;i++){
    if(std::string(argv[i])=="--headless")headless=true;
    else if(std::string(argv[i])=="--panel"&&i+1<argc)panelRaw=argv[++i];
  }
  if(!glfwInit())return 1;
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR,3);glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR,3);
  glfwWindowHint(GLFW_OPENGL_PROFILE,GLFW_OPENGL_CORE_PROFILE);
  if(headless)glfwWindowHint(GLFW_VISIBLE,GLFW_FALSE);
  GLFWwindow* win=glfwCreateWindow(1224,374,"sc5 ui3d phase4",nullptr,nullptr);
  if(!win){glfwTerminate();return 2;}
  glfwMakeContextCurrent(win);
  if(!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)){std::fprintf(stderr,"glad load failed\n");return 3;}
  std::printf("GL: %s\n",glGetString(GL_VERSION));
  std::string vs=slurp("shaders/basic.vert");if(vs.empty())vs=slurp("ui3d/shaders/basic.vert");
  std::string fs=slurp("shaders/basic.frag");if(fs.empty())fs=slurp("ui3d/shaders/basic.frag");
  if(vs.empty()||fs.empty()){std::fprintf(stderr,"missing shaders\n");return 4;}
  GLuint P=mkprog(vs.c_str(),fs.c_str());

  std::vector<V> verts;std::vector<unsigned> idx;
  chassis(verts,idx,12.f);
  cyl(verts,idx,KX,KY,KR,16);
  int nBtn=0,nLed=0;
  for(int i=0;i<kLegacyN;i++){
    const Ctrl&c=kLegacy[i];
    float z=c.led?1.5f:1.2f;
    raised(verts,idx,c.x,c.y,c.w,c.h,z);
    if(c.led)nLed++;else nBtn++;
  }

  GLuint vao,vbo,ebo;glGenVertexArrays(1,&vao);glGenBuffers(1,&vbo);glGenBuffers(1,&ebo);
  glBindVertexArray(vao);glBindBuffer(GL_ARRAY_BUFFER,vbo);
  glBufferData(GL_ARRAY_BUFFER,verts.size()*sizeof(V),verts.data(),GL_STATIC_DRAW);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,ebo);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER,idx.size()*sizeof(unsigned),idx.data(),GL_STATIC_DRAW);
  glEnableVertexAttribArray(0);glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,sizeof(V),(void*)0);
  glEnableVertexAttribArray(1);glVertexAttribPointer(1,3,GL_FLOAT,GL_FALSE,sizeof(V),(void*)(3*sizeof(float)));
  glEnableVertexAttribArray(2);glVertexAttribPointer(2,2,GL_FLOAT,GL_FALSE,sizeof(V),(void*)(6*sizeof(float)));

  int tw=0,th=0;GLuint T=0;
  if(panelRaw)T=loadRaw(panelRaw,&tw,&th);
  if(!T){T=procTex();std::printf("panel: procedural fallback\n");}
  else std::printf("panel: %s %dx%d\n",panelRaw,tw,th);
  glEnable(GL_DEPTH_TEST);

  float l=0,r=W,b=H,t=0,n=-200.f,f=200.f;
  float mvp[16]={2/(r-l),0,0,0, 0,2/(t-b),0,0, 0,0,-2/(f-n),0, -(r+l)/(r-l),-(t+b)/(t-b),-(f+n)/(f-n),1};
  float I[16]={1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1};
  int frames=headless?1:1000000;
  while(frames-->0&&!glfwWindowShouldClose(win)){
    int ww,hh;glfwGetFramebufferSize(win,&ww,&hh);glViewport(0,0,ww,hh);
    glClearColor(.05f,.05f,.07f,1);glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
    glUseProgram(P);
    glUniformMatrix4fv(glGetUniformLocation(P,"uMVP"),1,GL_FALSE,mvp);
    glUniformMatrix4fv(glGetUniformLocation(P,"uModel"),1,GL_FALSE,I);
    glUniform3f(glGetUniformLocation(P,"uLightDir"),.35f,-.45f,.8f);
    glActiveTexture(GL_TEXTURE0);glBindTexture(GL_TEXTURE_2D,T);
    glUniform1i(glGetUniformLocation(P,"uAlbedo"),0);
    glUniform1f(glGetUniformLocation(P,"uUseTexture"),1.f);
    glUniform3f(glGetUniformLocation(P,"uEmissive"),0.02f,0.01f,0.0f);
    glUniform3f(glGetUniformLocation(P,"uFlatColor"),.2f,.2f,.22f);
    glBindVertexArray(vao);glDrawElements(GL_TRIANGLES,(GLsizei)idx.size(),GL_UNSIGNED_INT,0);
    glfwSwapBuffers(win);glfwPollEvents();if(headless)break;
  }
  std::printf("phase4_ok verts=%zu indices=%zu buttons=%d leds=%d\n",verts.size(),idx.size(),nBtn,nLed);
  glfwDestroyWindow(win);glfwTerminate();return 0;
}
