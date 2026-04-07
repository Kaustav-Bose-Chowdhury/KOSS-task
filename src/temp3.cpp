#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include <iostream>
#include <vector>

const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;

/* ================= SHADER ================= */

class Shader
{
public:
    unsigned int ID;

    Shader(const char* vs,const char* fs)
    {
        unsigned int vertex = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(vertex,1,&vs,NULL);
        glCompileShader(vertex);

        unsigned int fragment = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(fragment,1,&fs,NULL);
        glCompileShader(fragment);

        ID = glCreateProgram();

        glAttachShader(ID,vertex);
        glAttachShader(ID,fragment);
        glLinkProgram(ID);

        glDeleteShader(vertex);
        glDeleteShader(fragment);
    }

    void use()
    {
        glUseProgram(ID);
    }

    void setMat4(const std::string &name, glm::mat4 mat)
    {
        glUniformMatrix4fv(glGetUniformLocation(ID,name.c_str()),1,GL_FALSE,glm::value_ptr(mat));
    }

    void setVec3(const std::string &name, glm::vec3 v)
    {
        glUniform3fv(glGetUniformLocation(ID,name.c_str()),1,&v[0]);
    }
};

/* ================= CAMERA ================= */

class Camera
{
public:

    glm::vec3 Position{0.0f,0.0f,5.0f};
    glm::vec3 Front{0.0f,0.0f,-1.0f};
    glm::vec3 Up{0.0f,1.0f,0.0f};

    float yaw=-90.0f;
    float pitch=0.0f;

    float lastX=SCR_WIDTH/2;
    float lastY=SCR_HEIGHT/2;

    bool firstMouse=true;

    float deltaTime=0;
    float lastFrame=0;

    glm::mat4 getView()
    {
        return glm::lookAt(Position,Position+Front,Up);
    }

    void updateTime()
    {
        float currentFrame = glfwGetTime();
        deltaTime = currentFrame-lastFrame;
        lastFrame=currentFrame;
    }

    void keyboard(GLFWwindow* window)
    {
        float speed = 3.5f * deltaTime;

        if(glfwGetKey(window,GLFW_KEY_W)==GLFW_PRESS)
            Position += speed * Front;

        if(glfwGetKey(window,GLFW_KEY_S)==GLFW_PRESS)
            Position -= speed * Front;

        if(glfwGetKey(window,GLFW_KEY_A)==GLFW_PRESS)
            Position -= glm::normalize(glm::cross(Front,Up))*speed;

        if(glfwGetKey(window,GLFW_KEY_D)==GLFW_PRESS)
            Position += glm::normalize(glm::cross(Front,Up))*speed;
    }

    void mouse(double xpos,double ypos)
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

        if(pitch>89) pitch=89;
        if(pitch<-89) pitch=-89;

        glm::vec3 dir;

        dir.x = cos(glm::radians(yaw))*cos(glm::radians(pitch));
        dir.y = sin(glm::radians(pitch));
        dir.z = sin(glm::radians(yaw))*cos(glm::radians(pitch));

        Front = glm::normalize(dir);
    }
};

/* ================= WINDOW ================= */

class Window
{
public:

    GLFWwindow* window;

    Window(int width,int height,const char* title)
    {
        glfwInit();

        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR,3);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR,3);
        glfwWindowHint(GLFW_OPENGL_PROFILE,GLFW_OPENGL_CORE_PROFILE);

        window = glfwCreateWindow(width,height,title,NULL,NULL);

        if(!window)
        {
            std::cout<<"Failed to create window\n";
            glfwTerminate();
            exit(-1);
        }

        glfwMakeContextCurrent(window);

        gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);

        glEnable(GL_DEPTH_TEST);
    }

    bool shouldClose()
    {
        return glfwWindowShouldClose(window);
    }

    void swap()
    {
        glfwSwapBuffers(window);
    }

    void poll()
    {
        glfwPollEvents();
    }

};

/* ================= TEXTURE ================= */

class Texture
{
public:

    unsigned int ID;

    Texture(const char* path)
    {
        glGenTextures(1,&ID);
        glBindTexture(GL_TEXTURE_2D,ID);

        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_REPEAT);

        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);

        int w,h,c;

        unsigned char* data = stbi_load(path,&w,&h,&c,0);

        glTexImage2D(GL_TEXTURE_2D,0,GL_RGB,w,h,0,GL_RGB,GL_UNSIGNED_BYTE,data);

        glGenerateMipmap(GL_TEXTURE_2D);

        stbi_image_free(data);
    }

    void bind()
    {
        glBindTexture(GL_TEXTURE_2D,ID);
    }
};

/* ================= FPS ================= */

class FPSCounter
{
public:

    double lastTime = 0.0;
    int frames = 0;

    void update(GLFWwindow* window)
    {
        double currentTime = glfwGetTime();
        frames++;

        if(currentTime - lastTime >= 1.0)
        {
            std::string title =
                "OpenGL Scene | FPS: " + std::to_string(frames);

            glfwSetWindowTitle(window,title.c_str());

            frames = 0;
            lastTime = currentTime;
        }
    }
};

/* ================= CUBE ================= */

class Cube
{
public:

    unsigned int VAO,VBO;

    Cube()
    {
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

        glGenVertexArrays(1,&VAO);
        glGenBuffers(1,&VBO);

        glBindVertexArray(VAO);

        glBindBuffer(GL_ARRAY_BUFFER,VBO);
        glBufferData(GL_ARRAY_BUFFER,sizeof(vertices),vertices,GL_STATIC_DRAW);

        glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,3*sizeof(float),(void*)0);
        glEnableVertexAttribArray(0);
    }

    void draw()
    {
        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES,0,36);
    }
};

/* ================= APPLICATION ================= */

class Application
{

private:

    Window window;
    Camera camera;
    FPSCounter fps;

    Shader shader;
    Texture texture;

    Cube cube;

    glm::vec3 cubePositions[5] =
    {
        glm::vec3(0,0,0),
        glm::vec3(2,0,1),
        glm::vec3(-1.5,1,-2),
        glm::vec3(-3,0,-1),
        glm::vec3(1.5,1,-3)
    };

public:

    Application():

    window(SCR_WIDTH,SCR_HEIGHT,"OpenGL OOP Scene"),

    shader(
"#version 330 core\n"
"layout(location=0) in vec3 aPos;"
"uniform mat4 model;"
"uniform mat4 view;"
"uniform mat4 projection;"
"void main(){"
"gl_Position=projection*view*model*vec4(aPos,1);"
"}",

"#version 330 core\n"
"out vec4 FragColor;"
"void main(){"
"FragColor=vec4(1.0);}"
    ),

    texture("textures/container.png")

    {}

    void run()
    {

        while(!window.shouldClose())
        {

            camera.updateTime();
            camera.keyboard(window.window);

            fps.update(window.window);

            glClearColor(0.1,0.1,0.1,1);
            glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);

            shader.use();

            glm::mat4 view=camera.getView();

            glm::mat4 projection=glm::perspective(glm::radians(45.0f),(float)SCR_WIDTH/SCR_HEIGHT,0.1f,100.0f);

            shader.setMat4("view",view);
            shader.setMat4("projection",projection);

            for(int i=0;i<5;i++)
            {

                glm::mat4 model=glm::mat4(1);

                model=glm::translate(model,cubePositions[i]);

                model=glm::rotate(model,(float)glfwGetTime()+i,glm::vec3(1,0.3,0.5));

                shader.setMat4("model",model);

                cube.draw();

            }

            window.swap();
            window.poll();
        }

    }

};

/* ================= MAIN ================= */

int main()
{
    Application app;
    app.run();
}