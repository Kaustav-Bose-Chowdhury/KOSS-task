#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include <iostream>

const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;

/* CAMERA */

glm::vec3 cameraPos(0.0f,0.0f,5.0f);
glm::vec3 cameraFront(0.0f,0.0f,-1.0f);
glm::vec3 cameraUp(0.0f,1.0f,0.0f);

float yaw=-90.0f;
float pitch=0.0f;

float lastX=SCR_WIDTH/2;
float lastY=SCR_HEIGHT/2;

bool firstMouse=true;

float deltaTime=0.0f;
float lastFrame=0.0f;

/* LIGHTS */

glm::vec3 lightPositions[] = {
glm::vec3( 2.0f, 1.0f, 2.0f),
glm::vec3(-2.0f, 1.0f, 2.0f),
glm::vec3( 2.0f, 1.0f,-2.0f),
glm::vec3(-2.0f, 1.0f,-2.0f)
};

glm::vec3 lightColors[] = {
glm::vec3(1.0f,0.3f,0.3f),
glm::vec3(0.3f,1.0f,0.3f),
glm::vec3(0.3f,0.3f,1.0f),
glm::vec3(1.0f,1.0f,0.3f)
};

void framebuffer_size_callback(GLFWwindow* window,int width,int height)
{
glViewport(0,0,width,height);
}

void processInput(GLFWwindow* window)
{
float speed=4.0f*deltaTime;

if(glfwGetKey(window,GLFW_KEY_W)==GLFW_PRESS)
cameraPos+=speed*cameraFront;

if(glfwGetKey(window,GLFW_KEY_S)==GLFW_PRESS)
cameraPos-=speed*cameraFront;

if(glfwGetKey(window,GLFW_KEY_A)==GLFW_PRESS)
cameraPos-=glm::normalize(glm::cross(cameraFront,cameraUp))*speed;

if(glfwGetKey(window,GLFW_KEY_D)==GLFW_PRESS)
cameraPos+=glm::normalize(glm::cross(cameraFront,cameraUp))*speed;
}

void mouse_callback(GLFWwindow* window,double xpos,double ypos)
{

if(firstMouse)
{
lastX=xpos;
lastY=ypos;
firstMouse=false;
}

float xoffset=xpos-lastX;
float yoffset=lastY-ypos;

lastX=xpos;
lastY=ypos;

float sensitivity=0.1f;

xoffset*=sensitivity;
yoffset*=sensitivity;

yaw+=xoffset;
pitch+=yoffset;

if(pitch>89.0f) pitch=89.0f;
if(pitch<-89.0f) pitch=-89.0f;

glm::vec3 direction;

direction.x=cos(glm::radians(yaw))*cos(glm::radians(pitch));
direction.y=sin(glm::radians(pitch));
direction.z=sin(glm::radians(yaw))*cos(glm::radians(pitch));

cameraFront=glm::normalize(direction);
}

unsigned int createShader(const char* vs,const char* fs)
{

unsigned int vertex=glCreateShader(GL_VERTEX_SHADER);
glShaderSource(vertex,1,&vs,NULL);
glCompileShader(vertex);

unsigned int fragment=glCreateShader(GL_FRAGMENT_SHADER);
glShaderSource(fragment,1,&fs,NULL);
glCompileShader(fragment);

unsigned int program=glCreateProgram();

glAttachShader(program,vertex);
glAttachShader(program,fragment);
glLinkProgram(program);

glDeleteShader(vertex);
glDeleteShader(fragment);

return program;
}

int main()
{

glfwInit();

glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR,3);
glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR,3);
glfwWindowHint(GLFW_OPENGL_PROFILE,GLFW_OPENGL_CORE_PROFILE);

GLFWwindow* window=glfwCreateWindow(SCR_WIDTH,SCR_HEIGHT,"OpenGL Scene",NULL,NULL);
glfwMakeContextCurrent(window);

glfwSetCursorPosCallback(window,mouse_callback);
glfwSetInputMode(window,GLFW_CURSOR,GLFW_CURSOR_DISABLED);

gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);

glEnable(GL_DEPTH_TEST);

/* CUBE VERTICES */

float vertices[] = {
 // positions        // normals         // texcoords

 // back face
 -0.5f,-0.5f,-0.5f, 0.0f,0.0f,-1.0f, 0.0f,0.0f,
  0.5f,-0.5f,-0.5f, 0.0f,0.0f,-1.0f, 1.0f,0.0f,
  0.5f, 0.5f,-0.5f, 0.0f,0.0f,-1.0f, 1.0f,1.0f,
  0.5f, 0.5f,-0.5f, 0.0f,0.0f,-1.0f, 1.0f,1.0f,
 -0.5f, 0.5f,-0.5f, 0.0f,0.0f,-1.0f, 0.0f,1.0f,
 -0.5f,-0.5f,-0.5f, 0.0f,0.0f,-1.0f, 0.0f,0.0f,

 // front face
 -0.5f,-0.5f,0.5f, 0.0f,0.0f,1.0f, 0.0f,0.0f,
  0.5f,-0.5f,0.5f, 0.0f,0.0f,1.0f, 1.0f,0.0f,
  0.5f, 0.5f,0.5f, 0.0f,0.0f,1.0f, 1.0f,1.0f,
  0.5f, 0.5f,0.5f, 0.0f,0.0f,1.0f, 1.0f,1.0f,
 -0.5f, 0.5f,0.5f, 0.0f,0.0f,1.0f, 0.0f,1.0f,
 -0.5f,-0.5f,0.5f, 0.0f,0.0f,1.0f, 0.0f,0.0f,

 // left face
 -0.5f, 0.5f, 0.5f,-1.0f,0.0f,0.0f, 1.0f,0.0f,
 -0.5f, 0.5f,-0.5f,-1.0f,0.0f,0.0f, 1.0f,1.0f,
 -0.5f,-0.5f,-0.5f,-1.0f,0.0f,0.0f, 0.0f,1.0f,
 -0.5f,-0.5f,-0.5f,-1.0f,0.0f,0.0f, 0.0f,1.0f,
 -0.5f,-0.5f, 0.5f,-1.0f,0.0f,0.0f, 0.0f,0.0f,
 -0.5f, 0.5f, 0.5f,-1.0f,0.0f,0.0f, 1.0f,0.0f,

 // right face
 0.5f, 0.5f, 0.5f,1.0f,0.0f,0.0f, 1.0f,0.0f,
 0.5f, 0.5f,-0.5f,1.0f,0.0f,0.0f, 1.0f,1.0f,
 0.5f,-0.5f,-0.5f,1.0f,0.0f,0.0f, 0.0f,1.0f,
 0.5f,-0.5f,-0.5f,1.0f,0.0f,0.0f, 0.0f,1.0f,
 0.5f,-0.5f, 0.5f,1.0f,0.0f,0.0f, 0.0f,0.0f,
 0.5f, 0.5f, 0.5f,1.0f,0.0f,0.0f, 1.0f,0.0f,

 // bottom
 -0.5f,-0.5f,-0.5f,0.0f,-1.0f,0.0f, 0.0f,1.0f,
 0.5f,-0.5f,-0.5f,0.0f,-1.0f,0.0f, 1.0f,1.0f,
 0.5f,-0.5f, 0.5f,0.0f,-1.0f,0.0f, 1.0f,0.0f,
 0.5f,-0.5f, 0.5f,0.0f,-1.0f,0.0f, 1.0f,0.0f,
 -0.5f,-0.5f, 0.5f,0.0f,-1.0f,0.0f, 0.0f,0.0f,
 -0.5f,-0.5f,-0.5f,0.0f,-1.0f,0.0f, 0.0f,1.0f,

 // top
 -0.5f,0.5f,-0.5f,0.0f,1.0f,0.0f, 0.0f,1.0f,
 0.5f,0.5f,-0.5f,0.0f,1.0f,0.0f, 1.0f,1.0f,
 0.5f,0.5f,0.5f,0.0f,1.0f,0.0f, 1.0f,0.0f,
 0.5f,0.5f,0.5f,0.0f,1.0f,0.0f, 1.0f,0.0f,
 -0.5f,0.5f,0.5f,0.0f,1.0f,0.0f, 0.0f,0.0f,
 -0.5f,0.5f,-0.5f,0.0f,1.0f,0.0f, 0.0f,1.0f
};

/* BUFFERS */

unsigned int VBO, cubeVAO;

glGenVertexArrays(1,&cubeVAO);
glGenBuffers(1,&VBO);

glBindVertexArray(cubeVAO);

glBindBuffer(GL_ARRAY_BUFFER,VBO);
glBufferData(GL_ARRAY_BUFFER,sizeof(vertices),vertices,GL_STATIC_DRAW);

glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,8*sizeof(float),(void*)0);
glEnableVertexAttribArray(0);

glVertexAttribPointer(1,3,GL_FLOAT,GL_FALSE,8*sizeof(float),(void*)(3*sizeof(float)));
glEnableVertexAttribArray(1);

glVertexAttribPointer(2,2,GL_FLOAT,GL_FALSE,8*sizeof(float),(void*)(6*sizeof(float)));
glEnableVertexAttribArray(2);

/* SHADERS */

const char* cubeVS=
"#version 330 core\n"
"layout (location=0) in vec3 aPos;"
"layout (location=1) in vec3 aNormal;"
"layout (location=2) in vec2 aTexCoord;"
"out vec3 FragPos;"
"out vec3 Normal;"
"out vec2 TexCoord;"
"uniform mat4 model;"
"uniform mat4 view;"
"uniform mat4 projection;"
"void main(){"
"FragPos=vec3(model*vec4(aPos,1.0));"
"Normal=aNormal;"
"TexCoord=aTexCoord;"
"gl_Position=projection*view*vec4(FragPos,1.0);"
"}";

"#version 330 core\n"
"layout (location = 0) in vec3 aPos;"
"layout (location = 1) in vec3 aNormal;"
"layout (location = 2) in vec2 aTexCoord;"
"out vec3 FragPos;"
"out vec3 Normal;"
"out vec2 TexCoord;"
"uniform mat4 model;"
"uniform mat4 view;"
"uniform mat4 projection;"
"void main()"
"{"
"FragPos = vec3(model * vec4(aPos,1.0));"
"Normal = mat3(transpose(inverse(model))) * aNormal;"
"TexCoord = aTexCoord;"
"gl_Position = projection * view * vec4(FragPos,1.0);"
"}";

const char* cubeFS=
"#version 330 core\n"
"out vec4 FragColor;"
"in vec3 FragPos;"
"in vec3 Normal;"
"in vec2 TexCoord;"
"uniform vec3 lightPos;"
"uniform vec3 lightColor;"
"uniform vec3 viewPos;"
"uniform sampler2D texture1;"
"void main(){"
"float ambientStrength=0.2;"
"vec3 ambient=ambientStrength*lightColor;"
"vec3 norm=normalize(Normal);"
"vec3 lightDir=normalize(lightPos-FragPos);"
"float diff=max(dot(norm,lightDir),0.0);"
"vec3 diffuse=diff*lightColor;"
"vec3 viewDir=normalize(viewPos-FragPos);"
"vec3 reflectDir=reflect(-lightDir,norm);"
"float spec=pow(max(dot(viewDir,reflectDir),0.0),32);"
"vec3 specular=0.5*spec*lightColor;"
"vec3 result=(ambient+diffuse+specular)*texture(texture1,TexCoord).rgb;"
"FragColor=vec4(result,1.0);"
"}";

const char* lampFS=
"#version 330 core\n"
"out vec4 FragColor;"
"uniform vec3 lightColor;"
"void main(){FragColor=vec4(lightColor,1.0);}";

unsigned int cubeShader=createShader(cubeVS,cubeFS);
unsigned int lampShader=createShader(cubeVS,lampFS);

/* TEXTURE */

unsigned int texture;

glGenTextures(1,&texture);
glBindTexture(GL_TEXTURE_2D,texture);

int w,h,c;

unsigned char* data=stbi_load("textures/container.png",&w,&h,&c,0);

glTexImage2D(GL_TEXTURE_2D,0,GL_RGB,w,h,0,GL_RGB,GL_UNSIGNED_BYTE,data);
glGenerateMipmap(GL_TEXTURE_2D);

stbi_image_free(data);

/* LOOP */

while(!glfwWindowShouldClose(window))
{

float currentFrame=glfwGetTime();
deltaTime=currentFrame-lastFrame;
lastFrame=currentFrame;

processInput(window);

glClearColor(0.1,0.1,0.1,1);
glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);

glm::mat4 view=glm::lookAt(cameraPos,cameraPos+cameraFront,cameraUp);
glm::mat4 projection=glm::perspective(glm::radians(45.0f),(float)SCR_WIDTH/SCR_HEIGHT,0.1f,100.0f);

/* DRAW CUBES */

glUseProgram(cubeShader);

glUniform3fv(glGetUniformLocation(cubeShader,"viewPos"),1,&cameraPos[0]);
glUniformMatrix4fv(glGetUniformLocation(cubeShader,"view"),1,GL_FALSE,glm::value_ptr(view));
glUniformMatrix4fv(glGetUniformLocation(cubeShader,"projection"),1,GL_FALSE,glm::value_ptr(projection));

glBindVertexArray(cubeVAO);
glBindTexture(GL_TEXTURE_2D,texture);

for(int i=0;i<4;i++)
{

glUniform3fv(glGetUniformLocation(cubeShader,"lightPos"),1,&lightPositions[i][0]);
glUniform3fv(glGetUniformLocation(cubeShader,"lightColor"),1,&lightColors[i][0]);

glm::mat4 model=glm::mat4(1.0f);
model=glm::rotate(model,(float)glfwGetTime(),glm::vec3(1,0.3,0.5));

glUniformMatrix4fv(glGetUniformLocation(cubeShader,"model"),1,GL_FALSE,glm::value_ptr(model));

glDrawArrays(GL_TRIANGLES,0,36);

}

/* DRAW LIGHT CUBES */

glUseProgram(lampShader);

glUniformMatrix4fv(glGetUniformLocation(lampShader,"view"),1,GL_FALSE,glm::value_ptr(view));
glUniformMatrix4fv(glGetUniformLocation(lampShader,"projection"),1,GL_FALSE,glm::value_ptr(projection));

for(int i=0;i<4;i++)
{

glm::mat4 model=glm::mat4(1.0f);
model=glm::translate(model,lightPositions[i]);
model=glm::scale(model,glm::vec3(0.2f));

glUniformMatrix4fv(glGetUniformLocation(lampShader,"model"),1,GL_FALSE,glm::value_ptr(model));
glUniform3fv(glGetUniformLocation(lampShader,"lightColor"),1,&lightColors[i][0]);

glDrawArrays(GL_TRIANGLES,0,36);

}

glfwSwapBuffers(window);
glfwPollEvents();
}

glfwTerminate();
}