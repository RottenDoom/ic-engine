#include <ic_engine.h>
#include <glad/glad.h>

int main()
{
        ic::window_props w;
        ic_create_application(&w);

        IC_TRACE("Trace message");
        IC_INFO("Info message");
        IC_WARN("Warning message");
        IC_ERROR("Error message");

        try
        {
                throw std::runtime_error("Artificial test excepetion");
        }
        catch (const std::exception &e)
        {
                IC_ERROR("Exception caught: {}", e.what());
        }

        try
        {
                throw std::runtime_error("Artificial test excepetion");
        }
        catch (const std::exception &e)
        {
                IC_CRITICAL("Exception caught: {}", e.what());
        }

        IC_CORE_ASSERT(false, "Artificial assertion failure");
        IC_CORE_ASSERT(false, "Expected {}, got {}", 10, 20);

        IC_CORE_INFO("Testing OpenGL debug callback");

        glDebugMessageInsert(GL_DEBUG_SOURCE_APPLICATION,
                             GL_DEBUG_TYPE_MARKER,
                             1000,
                             GL_DEBUG_SEVERITY_NOTIFICATION,
                             -1,
                             "Artificial notification");

        glDebugMessageInsert(GL_DEBUG_SOURCE_APPLICATION,
                             GL_DEBUG_TYPE_ERROR,
                             1001,
                             GL_DEBUG_SEVERITY_HIGH,
                             -1,
                             "Artificial high severity error");

        ic_app_destroy();
}
