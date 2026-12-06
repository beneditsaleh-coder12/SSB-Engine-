#include "GridRenderer.h"

#include <iostream>
#include <vector>

namespace SSB::Editor {
namespace {
GLuint Compile(GLenum type, const char* source) {
    const GLuint shader=glCreateShader(type); glShaderSource(shader,1,&source,nullptr); glCompileShader(shader);
    GLint ok=GL_FALSE;glGetShaderiv(shader,GL_COMPILE_STATUS,&ok);if(ok)return shader;
    GLint n=0;glGetShaderiv(shader,GL_INFO_LOG_LENGTH,&n);std::vector<char> log(static_cast<std::size_t>(n)+1);
    glGetShaderInfoLog(shader,n,nullptr,log.data());std::cerr<<"Grid shader error: "<<log.data()<<'\n';glDeleteShader(shader);return 0;
}
GLuint CreateProgram() {
    constexpr const char* vs=R"(#version 450 core
layout(location=0) in vec3 aPosition;uniform mat4 uViewProjection;out vec3 vWorld;
void main(){vWorld=aPosition;gl_Position=uViewProjection*vec4(aPosition,1.0);})";
    constexpr const char* fs=R"(#version 450 core
in vec3 vWorld;out vec4 FragColor;
void main(){
 vec2 p=vWorld.xz; vec2 cell=floor(p); float checker=mod(cell.x+cell.y,2.0);
 vec3 base=mix(vec3(0.105,0.115,0.135),vec3(0.135,0.147,0.17),checker);
 vec2 edge=abs(fract(p-0.5)-0.5)/max(fwidth(p),vec2(1e-4));
 float line=1.0-min(min(edge.x,edge.y),1.0); base=mix(base,vec3(0.30,0.33,0.38),line*0.48);
 float axisX=1.0-smoothstep(0.0,max(fwidth(p.y)*1.4,0.008),abs(p.y));
 float axisZ=1.0-smoothstep(0.0,max(fwidth(p.x)*1.4,0.008),abs(p.x));
 base=mix(base,vec3(0.70,0.19,0.16),axisX*0.9);base=mix(base,vec3(0.20,0.40,0.78),axisZ*0.9);
 float fade=1.0-smoothstep(42.0,50.0,length(p));FragColor=vec4(base,fade*0.94);
})";
    const GLuint v=Compile(GL_VERTEX_SHADER,vs),f=Compile(GL_FRAGMENT_SHADER,fs);if(!v||!f){if(v)glDeleteShader(v);if(f)glDeleteShader(f);return 0;}
    const GLuint program=glCreateProgram();glAttachShader(program,v);glAttachShader(program,f);glLinkProgram(program);glDeleteShader(v);glDeleteShader(f);
    GLint ok=GL_FALSE;glGetProgramiv(program,GL_LINK_STATUS,&ok);if(!ok){glDeleteProgram(program);return 0;}return program;
}
}

bool GridRenderer::Initialize(float halfExtent,float spacing) {
    if(IsInitialized())return true;if(halfExtent<=0||spacing<=0)return false;
    m_ShaderProgram=CreateProgram();if(!m_ShaderProgram)return false;
    m_ViewProjectionLocation=glGetUniformLocation(m_ShaderProgram,"uViewProjection");
    const float y=-0.085f;const float v[]={-halfExtent,y,-halfExtent, halfExtent,y,-halfExtent, halfExtent,y,halfExtent,
        -halfExtent,y,-halfExtent, halfExtent,y,halfExtent, -halfExtent,y,halfExtent};m_VertexCount=6;
    glGenVertexArrays(1,&m_VAO);glGenBuffers(1,&m_VBO);glBindVertexArray(m_VAO);glBindBuffer(GL_ARRAY_BUFFER,m_VBO);
    glBufferData(GL_ARRAY_BUFFER,sizeof(v),v,GL_STATIC_DRAW);glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,3*sizeof(float),nullptr);glEnableVertexAttribArray(0);
    glBindBuffer(GL_ARRAY_BUFFER,0);glBindVertexArray(0);return true;
}
void GridRenderer::Render(const float* vp) const {
    if(!IsInitialized()||!vp)return;GLboolean depthMask=GL_TRUE;glGetBooleanv(GL_DEPTH_WRITEMASK,&depthMask);
    glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);glDepthMask(GL_FALSE);
    glUseProgram(m_ShaderProgram);glUniformMatrix4fv(m_ViewProjectionLocation,1,GL_FALSE,vp);glBindVertexArray(m_VAO);glDrawArrays(GL_TRIANGLES,0,m_VertexCount);
    glBindVertexArray(0);glUseProgram(0);glDepthMask(depthMask);glDisable(GL_BLEND);
}
void GridRenderer::Shutdown(){if(m_VBO)glDeleteBuffers(1,&m_VBO);if(m_VAO)glDeleteVertexArrays(1,&m_VAO);if(m_ShaderProgram)glDeleteProgram(m_ShaderProgram);m_VBO=m_VAO=m_ShaderProgram=0;m_VertexCount=0;m_ViewProjectionLocation=-1;}
bool GridRenderer::IsInitialized() const{return m_VAO&&m_VBO&&m_ShaderProgram;}
}
