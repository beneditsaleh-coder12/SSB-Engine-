#include <SSB/UI/OpenGLRenderer.h>

#include <glad/gl.h>
#include <array>
#include <algorithm>
#include <cmath>
#include <fstream>
#include <string>
#include <vector>

#define STB_TRUETYPE_IMPLEMENTATION
#include "ThirdParty/stb_truetype.h"

namespace SSB::UI {
namespace {
struct Vertex { float X, Y, R, G, B, A, U, V; };

GLuint Compile(GLenum kind, const char* source) {
    const GLuint shader = glCreateShader(kind);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);
    GLint ok = GL_FALSE;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
    if (ok == GL_FALSE) { glDeleteShader(shader); return 0; }
    return shader;
}

void Quad(std::vector<Vertex>& v, Rect r, Color c) {
    const Vertex a{r.X,r.Y,c.R,c.G,c.B,c.A,0,0}, b{r.X+r.W,r.Y,c.R,c.G,c.B,c.A,0,0};
    const Vertex d{r.X,r.Y+r.H,c.R,c.G,c.B,c.A,0,0}, e{r.X+r.W,r.Y+r.H,c.R,c.G,c.B,c.A,0,0};
    v.insert(v.end(), {a,b,e,a,e,d});
}

void TexturedQuad(std::vector<Vertex>& v,Rect r,Color c,Vec2 uv0,Vec2 uv1){
    const Vertex a{r.X,r.Y,c.R,c.G,c.B,c.A,uv0.X,uv0.Y},b{r.X+r.W,r.Y,c.R,c.G,c.B,c.A,uv1.X,uv0.Y};
    const Vertex d{r.X,r.Y+r.H,c.R,c.G,c.B,c.A,uv0.X,uv1.Y},e{r.X+r.W,r.Y+r.H,c.R,c.G,c.B,c.A,uv1.X,uv1.Y};
    v.insert(v.end(),{a,b,e,a,e,d});
}
void Triangle(std::vector<Vertex>& v,Vec2 a,Vec2 b,Vec2 c,Color tint){
    const Vertex va{a.X,a.Y,tint.R,tint.G,tint.B,tint.A,0,0},vb{b.X,b.Y,tint.R,tint.G,tint.B,tint.A,0,0},vc{c.X,c.Y,tint.R,tint.G,tint.B,tint.A,0,0};v.insert(v.end(),{va,vb,vc});
}
void Line(std::vector<Vertex>& v,Vec2 a,Vec2 b,Color c,float thickness){
    const float dx=b.X-a.X,dy=b.Y-a.Y,length=std::sqrt(dx*dx+dy*dy);if(length<0.001f)return;const float ox=-dy/length*thickness*.5f,oy=dx/length*thickness*.5f;
    Triangle(v,{a.X+ox,a.Y+oy},{b.X+ox,b.Y+oy},{b.X-ox,b.Y-oy},c);Triangle(v,{a.X+ox,a.Y+oy},{b.X-ox,b.Y-oy},{a.X-ox,a.Y-oy},c);
}

std::array<std::uint8_t, 5> FallbackGlyph(char input) {
    const char c = input >= 'a' && input <= 'z' ? static_cast<char>(input - 'a' + 'A') : input;
    switch (c) {
    case 'A': return {14,17,31,17,17}; case 'B': return {30,17,30,17,30};
    case 'C': return {14,17,16,17,14}; case 'D': return {30,17,17,17,30};
    case 'E': return {31,16,30,16,31}; case 'F': return {31,16,30,16,16};
    case 'G': return {14,17,23,17,15}; case 'H': return {17,17,31,17,17};
    case 'I': return {31,4,4,4,31}; case 'J': return {7,2,2,18,12};
    case 'K': return {17,18,28,18,17}; case 'L': return {16,16,16,16,31};
    case 'M': return {17,27,21,17,17}; case 'N': return {17,25,21,19,17};
    case 'O': return {14,17,17,17,14}; case 'P': return {30,17,30,16,16};
    case 'Q': return {14,17,17,21,10}; case 'R': return {30,17,30,18,17};
    case 'S': return {15,16,14,1,30}; case 'T': return {31,4,4,4,4};
    case 'U': return {17,17,17,17,14}; case 'V': return {17,17,17,10,4};
    case 'W': return {17,17,21,27,17}; case 'X': return {17,10,4,10,17};
    case 'Y': return {17,10,4,4,4}; case 'Z': return {31,2,4,8,31};
    case '0': return {14,17,19,17,14}; case '1': return {4,12,4,4,14};
    case '2': return {14,17,2,4,31}; case '3': return {30,1,6,1,30};
    case '4': return {2,6,10,31,2}; case '5': return {31,16,30,1,30};
    case '6': return {14,16,30,17,14}; case '7': return {31,1,2,4,4};
    case '8': return {14,17,14,17,14}; case '9': return {14,17,15,1,14};
    case '.': return {0,0,0,0,4}; case ':': return {0,4,0,4,0};
    case '-': return {0,0,31,0,0}; case '_': return {0,0,0,0,31};
    case '/': return {1,2,4,8,16}; case '\\': return {16,8,4,2,1};
    case ' ': return {0,0,0,0,0}; default: return {31,17,21,17,31};
    }
}
}

OpenGLRenderer::~OpenGLRenderer() { Shutdown(); }

bool OpenGLRenderer::Initialize(const char* fontPath) {
    if (m_Program) return true;
    constexpr const char* vs = "#version 330 core\nlayout(location=0) in vec2 p; layout(location=1) in vec4 c; layout(location=2) in vec2 uv; uniform vec2 viewport; out vec4 tint; out vec2 texCoord; void main(){gl_Position=vec4(p.x/viewport.x*2.0-1.0,1.0-p.y/viewport.y*2.0,0,1);tint=c;texCoord=uv;}";
    constexpr const char* fs = "#version 330 core\nin vec4 tint; in vec2 texCoord; uniform sampler2D imageTexture; uniform int textureMode; out vec4 color; void main(){vec4 sampleColor=texture(imageTexture,texCoord);color=textureMode==1?sampleColor*tint:(textureMode==2?vec4(tint.rgb,tint.a*sampleColor.r):tint);}";
    const GLuint vertex = Compile(GL_VERTEX_SHADER, vs), fragment = Compile(GL_FRAGMENT_SHADER, fs);
    if (!vertex || !fragment) { if(vertex)glDeleteShader(vertex); if(fragment)glDeleteShader(fragment); return false; }
    m_Program = glCreateProgram(); glAttachShader(m_Program, vertex); glAttachShader(m_Program, fragment); glLinkProgram(m_Program);
    glDeleteShader(vertex); glDeleteShader(fragment);
    GLint linked = GL_FALSE; glGetProgramiv(m_Program, GL_LINK_STATUS, &linked);
    if (linked == GL_FALSE) { Shutdown(); return false; }
    glGenVertexArrays(1, &m_VAO); glGenBuffers(1, &m_VBO);
    glBindVertexArray(m_VAO); glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
    glEnableVertexAttribArray(0); glVertexAttribPointer(0,2,GL_FLOAT,GL_FALSE,sizeof(Vertex),reinterpret_cast<void*>(0));
    glEnableVertexAttribArray(1); glVertexAttribPointer(1,4,GL_FLOAT,GL_FALSE,sizeof(Vertex),reinterpret_cast<void*>(2*sizeof(float)));
    glEnableVertexAttribArray(2); glVertexAttribPointer(2,2,GL_FLOAT,GL_FALSE,sizeof(Vertex),reinterpret_cast<void*>(6*sizeof(float)));
    glBindVertexArray(0);

    std::vector<unsigned char> fontBytes;
    if(fontPath&&*fontPath){std::ifstream file(fontPath,std::ios::binary);if(file){file.seekg(0,std::ios::end);const auto length=file.tellg();if(length>0){fontBytes.resize(static_cast<std::size_t>(length));file.seekg(0,std::ios::beg);file.read(reinterpret_cast<char*>(fontBytes.data()),length);}}}
    if(!fontBytes.empty()){
        constexpr int atlasSize=1024;std::vector<unsigned char> bitmap(static_cast<std::size_t>(atlasSize*atlasSize));std::array<stbtt_bakedchar,224> baked{};
        if(stbtt_BakeFontBitmap(fontBytes.data(),0,32.0f,bitmap.data(),atlasSize,atlasSize,32,static_cast<int>(baked.size()),baked.data())>0){
            glGenTextures(1,&m_FontTexture);glBindTexture(GL_TEXTURE_2D,m_FontTexture);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_EDGE);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE);
            GLint alignment=4;glGetIntegerv(GL_UNPACK_ALIGNMENT,&alignment);glPixelStorei(GL_UNPACK_ALIGNMENT,1);glTexImage2D(GL_TEXTURE_2D,0,GL_R8,atlasSize,atlasSize,0,GL_RED,GL_UNSIGNED_BYTE,bitmap.data());glPixelStorei(GL_UNPACK_ALIGNMENT,alignment);glBindTexture(GL_TEXTURE_2D,0);
            for(std::size_t i=0;i<baked.size();++i){const auto& b=baked[i];m_Glyphs[i]={static_cast<float>(b.x0),static_cast<float>(b.y0),static_cast<float>(b.x1),static_cast<float>(b.y1),static_cast<float>(b.x0)/atlasSize,static_cast<float>(b.y0)/atlasSize,static_cast<float>(b.x1)/atlasSize,static_cast<float>(b.y1)/atlasSize,b.xoff,b.yoff,b.xadvance};}m_HasFont=true;
        }
    }
    return true;
}

void OpenGLRenderer::Shutdown() noexcept {
    if (m_VBO) glDeleteBuffers(1,&m_VBO);
    if (m_VAO) glDeleteVertexArrays(1,&m_VAO);
    if (m_Program) glDeleteProgram(m_Program);
    if (m_FontTexture) glDeleteTextures(1,&m_FontTexture);
    m_VBO=m_VAO=m_Program=m_FontTexture=0;m_HasFont=false;
}

void OpenGLRenderer::Render(const DrawList& list, int width, int height) const {
    if (!m_Program || width <= 0 || height <= 0) return;
    std::vector<Vertex> vertices;
    std::uintptr_t batchTexture=0;int batchMode=0;
    glDisable(GL_DEPTH_TEST); glDisable(GL_SCISSOR_TEST); glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
    glUseProgram(m_Program); glUniform2f(glGetUniformLocation(m_Program,"viewport"),static_cast<float>(width),static_cast<float>(height));
    glUniform1i(glGetUniformLocation(m_Program,"imageTexture"),0);
    glBindVertexArray(m_VAO);glBindBuffer(GL_ARRAY_BUFFER,m_VBO);
    const auto flush=[&](){if(vertices.empty())return;glActiveTexture(GL_TEXTURE0);glBindTexture(GL_TEXTURE_2D,static_cast<GLuint>(batchTexture));glUniform1i(glGetUniformLocation(m_Program,"textureMode"),batchMode);glBufferData(GL_ARRAY_BUFFER,static_cast<GLsizeiptr>(vertices.size()*sizeof(Vertex)),vertices.data(),GL_STREAM_DRAW);glDrawArrays(GL_TRIANGLES,0,static_cast<GLsizei>(vertices.size()));vertices.clear();};
    bool scissorEnabled=false;Rect activeClip{};
    for (const DrawCommand& cmd : list.Commands()) {
        const bool sameClip=cmd.HasClip&&scissorEnabled&&cmd.ClipBounds.X==activeClip.X&&cmd.ClipBounds.Y==activeClip.Y&&cmd.ClipBounds.W==activeClip.W&&cmd.ClipBounds.H==activeClip.H;
        if(cmd.HasClip&&!sameClip){
            flush();scissorEnabled=true;activeClip=cmd.ClipBounds;glEnable(GL_SCISSOR_TEST);
            const GLint x=static_cast<GLint>(std::floor(cmd.ClipBounds.X));
            const GLint y=static_cast<GLint>(std::floor(static_cast<float>(height)-(cmd.ClipBounds.Y+cmd.ClipBounds.H)));
            const GLsizei w=static_cast<GLsizei>(std::max(0.0f,std::ceil(cmd.ClipBounds.W)));
            const GLsizei h=static_cast<GLsizei>(std::max(0.0f,std::ceil(cmd.ClipBounds.H)));
            glScissor(x,y,w,h);
        }else if(!cmd.HasClip&&scissorEnabled){flush();scissorEnabled=false;glDisable(GL_SCISSOR_TEST);}
        const std::uintptr_t texture=cmd.Kind==DrawKind::Image?cmd.Texture:(cmd.Kind==DrawKind::Text&&m_HasFont?m_FontTexture:0);
        const int textureMode=cmd.Kind==DrawKind::Image?1:(cmd.Kind==DrawKind::Text&&m_HasFont?2:0);
        if(batchTexture!=texture||batchMode!=textureMode){flush();batchTexture=texture;batchMode=textureMode;}
        if(cmd.Kind==DrawKind::Image){TexturedQuad(vertices,cmd.Bounds,cmd.Tint,cmd.UV0,cmd.UV1);continue;}
        if (cmd.Kind == DrawKind::Fill) Quad(vertices,cmd.Bounds,cmd.Tint);
        else if (cmd.Kind == DrawKind::Stroke) {
            const float t=cmd.Thickness; Quad(vertices,{cmd.Bounds.X,cmd.Bounds.Y,cmd.Bounds.W,t},cmd.Tint);
            Quad(vertices,{cmd.Bounds.X,cmd.Bounds.Y+cmd.Bounds.H-t,cmd.Bounds.W,t},cmd.Tint);
            Quad(vertices,{cmd.Bounds.X,cmd.Bounds.Y,t,cmd.Bounds.H},cmd.Tint);
            Quad(vertices,{cmd.Bounds.X+cmd.Bounds.W-t,cmd.Bounds.Y,t,cmd.Bounds.H},cmd.Tint);
        } else if(cmd.Kind==DrawKind::Line){Line(vertices,cmd.PointA,cmd.PointB,cmd.Tint,cmd.Thickness);}
        else if(cmd.Kind==DrawKind::TriangleFill){Triangle(vertices,cmd.PointA,cmd.PointB,cmd.PointC,cmd.Tint);}
        else if(cmd.Kind==DrawKind::Circle||cmd.Kind==DrawKind::CircleFill){
            const Vec2 center=cmd.PointA;const float radius=cmd.Bounds.W*.5f;const int count=std::max(8,cmd.Segments);Vec2 previous{center.X+radius,center.Y};
            for(int i=1;i<=count;++i){const float angle=static_cast<float>(i)*6.28318530718f/count;const Vec2 next{center.X+std::cos(angle)*radius,center.Y+std::sin(angle)*radius};if(cmd.Kind==DrawKind::CircleFill)Triangle(vertices,center,previous,next,cmd.Tint);else Line(vertices,previous,next,cmd.Tint,cmd.Thickness);previous=next;}
        } else if(cmd.Kind==DrawKind::Text) {
            if(m_HasFont){const float scale=std::max(cmd.Thickness/32.0f,0.25f);float x=cmd.Bounds.X,y=cmd.Bounds.Y+32.0f*scale;for(std::size_t i=0;i<cmd.Text.size();){unsigned char c=static_cast<unsigned char>(cmd.Text[i++]);unsigned codepoint=c;if(c>=0xC2&&c<=0xDF&&i<cmd.Text.size()){codepoint=((c&0x1F)<<6)|(static_cast<unsigned char>(cmd.Text[i++])&0x3F);}else if(c>=0xE0&&c<=0xEF&&i+1<cmd.Text.size()){codepoint=((c&0x0F)<<12)|((static_cast<unsigned char>(cmd.Text[i])&0x3F)<<6)|(static_cast<unsigned char>(cmd.Text[i+1])&0x3F);i+=2;}if(codepoint=='\n'){x=cmd.Bounds.X;y+=40.0f*scale;continue;}if(codepoint<32||codepoint>255)codepoint='?';const auto& g=m_Glyphs[codepoint-32];const float left=x+g.XOffset*scale,top=y+g.YOffset*scale;TexturedQuad(vertices,{left,top,(g.X1-g.X0)*scale,(g.Y1-g.Y0)*scale},cmd.Tint,{g.S0,g.T0},{g.S1,g.T1});x+=g.XAdvance*scale;}}
            else{const float pixel=std::max(cmd.Thickness/7.0f,1.0f);float x=cmd.Bounds.X,y=cmd.Bounds.Y;for(char c:cmd.Text){if(c=='\n'){x=cmd.Bounds.X;y+=pixel*8.0f;continue;}const auto rows=FallbackGlyph(c);for(int row=0;row<5;++row)for(int col=0;col<5;++col)if(rows[row]&(1u<<(4-col)))Quad(vertices,{x+col*pixel,y+row*pixel,pixel,pixel},cmd.Tint);x+=pixel*6.0f;}}
        }
    }
    flush();glDisable(GL_SCISSOR_TEST);glBindTexture(GL_TEXTURE_2D,0);glBindVertexArray(0);glUseProgram(0);glDisable(GL_BLEND);glEnable(GL_DEPTH_TEST);
}

}
