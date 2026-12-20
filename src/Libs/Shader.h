#ifndef SHADER____H
#define SHADER____H

#include <iostream>
#include <fstream>
#include <stdio.h>
#include <string>
#include <string.h>

#include <GL/glew.h>

class Shader
{
    public:
        Shader();
        ~Shader();

        Shader(const Shader&) = delete;
        Shader& operator=(const Shader&) = delete;

        // Return false on missing files or compile/link errors.
        bool CreateFromString(const char* vertexCode, const char* fragmentCode);
        bool CreateFromFiles(const char* vertexLocation, const char* fragmentLocation);
        std::string ReadFile(const char* fileLocation);

        void UseShader();
        void ClearShader();
        GLint GetUniformLocation(const char* uniformName)
        {
            return shader ? glGetUniformLocation(shader, uniformName) : -1;
        }
        bool IsValid() const { return shader != 0; }

    private:
        GLuint shader;
        bool CompileShaders(const char* vertexCode, const char* fragmentCode);
        GLuint AddShader(const char* shaderCode, GLenum shaderType);
};

#endif
