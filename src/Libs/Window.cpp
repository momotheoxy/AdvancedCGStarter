#include "Window.h"

Window::Window()
    : Window(800, 600, 3, 3)
{
}

Window::Window(GLint windowWidth, GLint windowHeight, GLint majorVersion, GLint minorVersion)
    : glfwMajorVersion(majorVersion), glfwMinorVersion(minorVersion),
      width(windowWidth), height(windowHeight)
{
}

Window::~Window()
{
    if (mainWindow)
        glfwDestroyWindow(mainWindow);
    if (glfwInitialised)
        glfwTerminate();
}

int Window::initialise()
{
    if (mainWindow)
        return 0;

    glfwSetErrorCallback([](int code, const char* description) {
        fprintf(stderr, "GLFW error %d: %s\n", code, description);
    });

    if (!glfwInit())
    {
        fprintf(stderr, "GLFW initialisation failed.\n");
        return 1;
    }
    glfwInitialised = true;

    // Request an OpenGL core profile. Lab 1 uses GLSL 330.
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, glfwMajorVersion);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, glfwMinorVersion);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    mainWindow = glfwCreateWindow(width, height, "Test Window", nullptr, nullptr);
    if (!mainWindow)
    {
        fprintf(stderr, "GLFW window creation failed.\n");
        glfwTerminate();
        glfwInitialised = false;
        return 1;
    }

    glfwMakeContextCurrent(mainWindow);

    glewExperimental = GL_TRUE;
    const GLenum result = glewInit();
    if (result != GLEW_OK)
    {
        fprintf(stderr, "GLEW initialisation failed: %s\n",
                reinterpret_cast<const char*>(glewGetErrorString(result)));
        glfwDestroyWindow(mainWindow);
        mainWindow = nullptr;
        glfwTerminate();
        glfwInitialised = false;
        return 1;
    }

    glEnable(GL_DEPTH_TEST);

    // Use framebuffer (pixel) dimensions, not logical window dimensions.
    glfwGetFramebufferSize(mainWindow, &bufferWidth, &bufferHeight);
    glViewport(0, 0, bufferWidth, bufferHeight);

    // Refresh the viewport when resized or moved to a high-DPI display.
    glfwSetFramebufferSizeCallback(mainWindow, [](GLFWwindow*, int pixelWidth, int pixelHeight) {
        glViewport(0, 0, pixelWidth, pixelHeight);
    });

    return 0;
}

void Window::updateBufferSize()
{
    if (mainWindow)
        glfwGetFramebufferSize(mainWindow, &bufferWidth, &bufferHeight);
}
