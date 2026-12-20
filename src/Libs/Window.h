#ifndef WINDOW____H
#define WINDOW____H

#include <stdio.h>
#include <GL/glew.h>
#include <GLFW/glfw3.h>

class Window
{
    public:
        Window();
        Window(GLint windowWidth, GLint windowHeight, GLint majorVersion, GLint minorVersion);
        ~Window();

        Window(const Window&) = delete;
        Window& operator=(const Window&) = delete;

        int initialise();

        GLint getBufferWidth() { updateBufferSize(); return bufferWidth; }
        GLint getBufferHeight() { updateBufferSize(); return bufferHeight; }

        bool getShouldClose() { return !mainWindow || glfwWindowShouldClose(mainWindow); }
        void swapBuffers() { if (mainWindow) glfwSwapBuffers(mainWindow); }

        GLFWwindow* getWindow() { return mainWindow; }

    private:
        void updateBufferSize();

        GLFWwindow* mainWindow = nullptr;
        bool glfwInitialised = false;
        GLint glfwMajorVersion, glfwMinorVersion;
        GLint width, height;
        GLint bufferWidth = 0, bufferHeight = 0;
};

#endif
