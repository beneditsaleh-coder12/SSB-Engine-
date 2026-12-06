#include "ColliderRenderer.h"
#include "../Scene/EditorScene.h"

#include <vector>
#include <cmath>
#include <iostream>

namespace SSB::Editor
{
    namespace
    {
        constexpr float Pi = 3.14159265358979323846f;
        constexpr int Segments = 32;

        GLuint CompileShader(GLenum type, const char* source)
        {

            const GLuint shader = glCreateShader(type);

            glShaderSource(shader, 1, &source, nullptr);
            glCompileShader(shader);

            GLint success = GL_FALSE;
            glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

            if (!success)
            {
                GLint length = 0;
                glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &length);

                std::vector<char> log(
                    static_cast<std::size_t>(length + 1)
                );


                glGetShaderInfoLog(
                    shader, length, nullptr, log.data()
                );

                std::cerr << "Collider shader error:\n"
                    << log.data() << '\n';

                glDeleteShader(shader);
                return 0;
            }

            return shader;
        }

        GLuint CreateProgram()
        {
            const char* vertexSource = R"(
                #version 450 core

                layout(location = 0) in vec3 aPosition;

                uniform mat4 uViewProjection;
                uniform mat4 uModel;

                void main()
                {
                    gl_Position =
                        uViewProjection *
                        uModel *
                        vec4(aPosition, 1.0);
                }
            )";

            const char* fragmentSource = R"(
                #version 450 core

                uniform vec3 uColor;

                out vec4 FragColor;


                void main()
                {
                    FragColor = vec4(uColor, 1.0);
                }
            )";

            const GLuint vertex =
                CompileShader(GL_VERTEX_SHADER, vertexSource);

            const GLuint fragment =
                CompileShader(GL_FRAGMENT_SHADER, fragmentSource);

            if (!vertex || !fragment)
            {
                if (vertex) glDeleteShader(vertex);
                if (fragment)

                    glDeleteShader(fragment);
                return 0;
            }

            const GLuint program = glCreateProgram();

            glAttachShader(program, vertex);
            glAttachShader(program, fragment);
            glLinkProgram(program);

            glDeleteShader(vertex);
            glDeleteShader(fragment);

            GLint success = GL_FALSE;
            glGetProgramiv(program, GL_LINK_STATUS, &success);

            if (!success)
            {
                GLint length = 0;

                glGetProgramiv(program, GL_INFO_LOG_LENGTH, &length);

                std::vector<char> log(
                    static_cast<std::size_t>(length + 1)
                );

                glGetProgramInfoLog(
                    program, length, nullptr, log.data()
                );

                std::cerr << "Collider program error:\n"
                    << log.data() << '\n';

                glDeleteProgram(program);
                return 0;
            }

            return program;
        }

        void AddLine(
            std::vector<float>& vertices,
            float x1, float y1, float z1,
            float x2, float y2, float z2)
        {
            vertices.insert(
                vertices.end(),
                { x1, y1, z1, x2, y2, z2 }
            );
        }

        void AddCircle(
            std::vector<float>& vertices,
            float radius,
            int axis,
            float offset = 0.0f)
        {
            for (int i = 0; i < Segments; ++i)

            {
                const float a =
                    2.0f * Pi * i / Segments;

                const float b =
                    2.0f * Pi * (i + 1) / Segments;

                const float x1 = radius * std::cos(a);
                const float y1 = radius * std::sin(a);
                const float x2 = radius * std::cos(b);
                const float y2 = radius * std::sin(b);

                if (axis == 0)
                    AddLine(vertices, offset, x1, y1, offset, x2, y2);
                else if (axis == 1)
                    AddLine(vertices, x1, offset, y1,

                        x2, offset, y2);
                else
                    AddLine(vertices, x1, y1, offset, x2, y2, offset);
            }
        }

        void BuildBox(std::vector<float>& vertices)
        {
            const float h = 0.5f;

            const float p[8][3] =
            {
                { -h,-h,-h },{ h,-h,-h },
                { h,h,-h },{ -h,h,-h },
                { -h,-h,h },{ h,-h,h },
                { h,h,h },{ -h,h,h }
            };

            constexpr int edges[12][2] =

            {
                { 0,1 },{ 1,2 },{ 2,3 },{ 3,0 },
                { 4,5 },{ 5,6 },{ 6,7 },{ 7,4 },
                { 0,4 },{ 1,5 },{ 2,6 },{ 3,7 }
            };

            for (const auto& edge : edges)
            {
                const auto& a = p[edge[0]];
                const auto& b = p[edge[1]];

                AddLine(
                    vertices,
                    a[0], a[1], a[2],
                    b[0], b[1], b[2]
                );
            }
        }

        void BuildSphere(std::vector<float>& vertices)

        {
            AddCircle(vertices, 0.5f, 0);
            AddCircle(vertices, 0.5f, 1);
            AddCircle(vertices, 0.5f, 2);
        }

        void BuildCylinder(std::vector<float>& vertices)
        {
            AddCircle(vertices, 0.5f, 1, -0.5f);
            AddCircle(vertices, 0.5f, 1, 0.5f);

            for (int i = 0; i < 8; ++i)
            {
                const float angle =
                    2.0f * Pi * i / 8.0f;

                const float x = 0.5f * std::cos(angle);
                const float z = 0.5f * std::sin(angle);


                AddLine(
                    vertices,
                    x, -0.5f, z,
                    x, 0.5f, z
                );
            }
        }

        void BuildCapsule(std::vector<float>& vertices)
        {
            constexpr float radius = 0.5f;
            constexpr float halfHeight = 0.5f;

            AddCircle(vertices, radius, 1, -halfHeight);
            AddCircle(vertices, radius, 1, halfHeight);

            for (int i = 0; i < 8; ++i)

            {
                const float angle =
                    2.0f * Pi * i / 8.0f;

                const float x = radius * std::cos(angle);
                const float z = radius * std::sin(angle);

                AddLine(
                    vertices,
                    x, -halfHeight, z,
                    x, halfHeight, z
                );
            }

            // Méridiens des deux demi-sphères.
            for (int i = 0; i < 8; ++i)
            {
                const float angle =
                    2.0f * Pi * i / 8.0f;


                const float x = std::cos(angle);
                const float z = std::sin(angle);

                for (int j = 0; j < 8; ++j)
                {
                    const float a =
                        Pi * 0.5f * j / 8.0f;

                    const float b =
                        Pi * 0.5f * (j + 1) / 8.0f;

                    AddLine(
                        vertices,
                        radius * x * std::cos(a),
                        halfHeight + radius * std::sin(a),
                        radius * z * std::cos(a),

                        radius * x * std::cos(b),
                        halfHeight + radius *

                        std::sin(b),
                        radius * z * std::cos(b)
                    );

                    AddLine(
                        vertices,
                        radius * x * std::cos(a),
                        -halfHeight - radius * std::sin(a),
                        radius * z * std::cos(a),

                        radius * x * std::cos(b),
                        -halfHeight - radius * std::sin(b),
                        radius * z * std::cos(b)
                    );
                }
            }
        }

        void BuildPlane(std::vector<float>&

            vertices)
        {
            constexpr float h = 0.5f;

            AddLine(vertices, -h, 0, -h, h, 0, -h);
            AddLine(vertices, h, 0, -h, h, 0, h);
            AddLine(vertices, h, 0, h, -h, 0, h);
            AddLine(vertices, -h, 0, h, -h, 0, -h);

            AddLine(vertices, -h, 0, 0, h, 0, 0);
            AddLine(vertices, 0, 0, -h, 0, 0, h);
        }

        void BuildGeometry(
            EditorColliderType type,
            std::vector<float>& vertices)
        {
            switch (type)
            {
            case EditorColliderType::Box3D:
                BuildBox(vertices);

                break;

            case EditorColliderType::Sphere3D:
                BuildSphere(vertices);
                break;

            case EditorColliderType::Capsule3D:
                BuildCapsule(vertices);
                break;

            case EditorColliderType::Cylinder3D:
                BuildCylinder(vertices);
                break;

            case EditorColliderType::Plane3D:
                BuildPlane(vertices);
                break;

            case EditorColliderType::Box2D:
                BuildBox(vertices);
                break;


            case EditorColliderType::Circle2D:
                AddCircle(vertices, 0.5f, 2);
                break;

            case EditorColliderType::Capsule2D:
                AddCircle(vertices, 0.5f, 2, -0.25f);
                AddCircle(vertices, 0.5f, 2, 0.25f);
                AddLine(vertices, -0.5f, 0, -0.25f,
                    -0.5f, 0, 0.25f);
                AddLine(vertices, 0.5f, 0, -0.25f,
                    0.5f, 0, 0.25f);
                break;

            case EditorColliderType::ConvexMesh3D:
            case EditorColliderType::TriangleMesh3D:
            case EditorColliderType::Polygon2D:
                // Ces formes nécessitent une géométrie de mesh.

                break;
            }
        }
    }

    bool ColliderRenderer::Initialize()
    {
        if (IsInitialized())
            return true;

        m_ShaderProgram = CreateProgram();

        if (!m_ShaderProgram)
            return false;

        m_ViewProjectionLocation =
            glGetUniformLocation(
                m_ShaderProgram,
                "uViewProjection"
            );

        m_ModelLocation =
            glGetUniformLocation(
                m_ShaderProgram,
                "uModel"
            );

        m_ColorLocation =
            glGetUniformLocation(
                m_ShaderProgram,
                "uColor"
            );

        glGenVertexArrays(1, &m_VAO);
        glGenBuffers(1, &m_VBO);

        if (!m_VAO || !m_VBO)
        {
            Shutdown();
            return false;
        }

        glBindVertexArray(m_VAO);
        glBindBuffer(GL_ARRAY_BUFFER, m_VBO);

        glEnableVertexAttribArray(0);

        glVertexAttribPointer(
            0,
            3,
            GL_FLOAT,
            GL_FALSE,
            3 * sizeof(float),
            nullptr
        );

        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindVertexArray(0);

        return true;
    }

    void ColliderRenderer::Render(
        const float* viewProjection,
        const float* model,
        EditorColliderType colliderType
    ) const
    {
        if (!IsInitialized() || !viewProjection || !model)
            return;

        std::vector<float> vertices;
        BuildGeometry(colliderType, vertices);

        if (vertices.empty())
            return;

        glBindBuffer(GL_ARRAY_BUFFER, m_VBO);

        glBufferData(
            GL_ARRAY_BUFFER,

            static_cast<GLsizeiptr>(
                vertices.size() * sizeof(float)
                ),
            vertices.data(),
            GL_DYNAMIC_DRAW
        );

        glUseProgram(m_ShaderProgram);

        glUniformMatrix4fv(
            m_ViewProjectionLocation,
            1,
            GL_FALSE,
            viewProjection
        );

        glUniformMatrix4fv(
            m_ModelLocation,
            1,
            GL_FALSE,
            model

        );

        // Jaune doré : gizmo de collider.
        glUniform3f(m_ColorLocation, 1.0f, 0.75f, 0.12f);

        GLboolean previousDepthMask = GL_TRUE;
        glGetBooleanv(GL_DEPTH_WRITEMASK, &previousDepthMask);

        const GLboolean depthEnabled =
            glIsEnabled(GL_DEPTH_TEST);

        glDepthMask(GL_FALSE);
        glDisable(GL_DEPTH_TEST);

        glBindVertexArray(m_VAO);

        glLineWidth(2.0f);


        glDrawArrays(
            GL_LINES,
            0,
            static_cast<GLsizei>(vertices.size() / 3)
        );

        glBindVertexArray(0);

        glDepthMask(previousDepthMask);

        if (depthEnabled)
            glEnable(GL_DEPTH_TEST);
        else
            glDisable(GL_DEPTH_TEST);

        glUseProgram(0);
        glBindBuffer(GL_ARRAY_BUFFER, 0);
    }

    void ColliderRenderer::Shutdown()
    {
        if (m_VBO)
            glDeleteBuffers(1, &m_VBO);

        if (m_VAO)
            glDeleteVertexArrays(1, &m_VAO);

        if (m_ShaderProgram)
            glDeleteProgram(m_ShaderProgram);

        m_VBO = 0;
        m_VAO = 0;
        m_ShaderProgram = 0;

        m_ViewProjectionLocation = -1;
        m_ModelLocation = -1;
        m_ColorLocation = -1;
        m_VertexCount = 0;
    }


    bool ColliderRenderer::IsInitialized() const noexcept
    {
        return m_VAO != 0 &&
            m_VBO != 0 &&
            m_ShaderProgram != 0;
    }
}
