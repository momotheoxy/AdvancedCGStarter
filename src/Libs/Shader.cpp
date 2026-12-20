#include "Shader.h"
#include <iterator>
#include <vector>

Shader::Shader()
    : shader(0)
{
}

Shader::~Shader()
{
    ClearShader();
}

bool Shader::CreateFromFiles(const char* vertexLocation, const char* fragmentLocation)
{
    const std::string vertexCode = ReadFile(vertexLocation);
    const std::string fragmentCode = ReadFile(fragmentLocation);
    if (vertexCode.empty() || fragmentCode.empty())
        return false;

    if (!CompileShaders(vertexCode.c_str(), fragmentCode.c_str()))
    {
        fprintf(stderr, "Shader files: %s | %s\n", vertexLocation, fragmentLocation);
        return false;
    }
    return true;
}

std::string Shader::ReadFile(const char* fileLocation)
{
    std::ifstream fileStream(fileLocation);
    if (!fileStream)
    {
        fprintf(stderr, "Failed to read shader file: %s\n", fileLocation);
        return "";
    }

    std::string content((std::istreambuf_iterator<char>(fileStream)),
                        std::istreambuf_iterator<char>());
    if (content.empty())
        fprintf(stderr, "Shader file is empty: %s\n", fileLocation);
    return content;
}

void Shader::UseShader()
{
    glUseProgram(shader);
}

void Shader::ClearShader()
{
    if (shader != 0)
    {
        glDeleteProgram(shader);
        shader = 0;
    }
}

bool Shader::CreateFromString(const char* vertexCode, const char* fragmentCode)
{
    return CompileShaders(vertexCode, fragmentCode);
}

bool Shader::CompileShaders(const char* vertexCode, const char* fragmentCode)
{
    const GLuint vertexShader = AddShader(vertexCode, GL_VERTEX_SHADER);
    if (!vertexShader)
        return false;

    const GLuint fragmentShader = AddShader(fragmentCode, GL_FRAGMENT_SHADER);
    if (!fragmentShader)
    {
        glDeleteShader(vertexShader);
        return false;
    }

    const GLuint program = glCreateProgram();
    if (!program)
    {
        fprintf(stderr, "Error creating shader program.\n");
        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);
        return false;
    }

    glAttachShader(program, vertexShader);
    glAttachShader(program, fragmentShader);
    glLinkProgram(program);

    GLint linked = GL_FALSE;
    glGetProgramiv(program, GL_LINK_STATUS, &linked);
    if (!linked)
    {
        GLint length = 0;
        glGetProgramiv(program, GL_INFO_LOG_LENGTH, &length);
        std::vector<GLchar> log(length > 0 ? length : 1, '\0');
        glGetProgramInfoLog(program, static_cast<GLsizei>(log.size()), nullptr, log.data());
        fprintf(stderr, "Error linking shader program: %s\n", log.data());
    }

    // A linked program no longer needs its individual shader objects.
    glDetachShader(program, vertexShader);
    glDetachShader(program, fragmentShader);
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    if (!linked)
    {
        glDeleteProgram(program);
        return false;
    }

    // Keep the last working program if a later recompile fails.
    ClearShader();
    shader = program;
    return true;
}

GLuint Shader::AddShader(const char* shaderCode, GLenum shaderType)
{
    if (!shaderCode || !*shaderCode)
    {
        fprintf(stderr, "Shader source is empty.\n");
        return 0;
    }
    const GLuint theShader = glCreateShader(shaderType);
    if (!theShader)
    {
        fprintf(stderr, "Error creating shader object.\n");
        return 0;
    }

    glShaderSource(theShader, 1, &shaderCode, nullptr);
    glCompileShader(theShader);

    GLint compiled = GL_FALSE;
    glGetShaderiv(theShader, GL_COMPILE_STATUS, &compiled);
    if (!compiled)
    {
        GLint length = 0;
        glGetShaderiv(theShader, GL_INFO_LOG_LENGTH, &length);
        std::vector<GLchar> log(length > 0 ? length : 1, '\0');
        glGetShaderInfoLog(theShader, static_cast<GLsizei>(log.size()), nullptr, log.data());
        fprintf(stderr, "Error compiling %s shader: %s\n",
                shaderType == GL_VERTEX_SHADER ? "vertex" : "fragment", log.data());
        glDeleteShader(theShader);
        return 0;
    }
    return theShader;
}
