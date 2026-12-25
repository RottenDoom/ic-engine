#ifndef WINDOW_H
#define WINDOW_H
#include "defines.h"
#include "events/event.h"

struct GLFWwindow;

namespace ic
{

struct IC_API window_props
{
        const char  *title;
        unsigned int width;
        unsigned int height;

        window_props(const char *title = "IC Engine v0.01", unsigned int width = 1280, unsigned int height = 720)
            : title(title), width(width), height(height)
        {
        }
};
	
class Window
{
public:
	Window(const window_props &props);
        ~Window();

	using eventCallbackFn = std::function<void(event&)>;

        void onUpdate();

        unsigned int getWidth() const { return m_data.width; }
        unsigned int getHeight() const { return m_data.height; }

        // Window attributes
        void setEventCallback(const eventCallbackFn &callback) { m_data.eventCallback = callback; }
        void setVSync(bool enabled);
        bool isVSync() const;

        GLFWwindow *GetNativeWindow() const { return m_Window; }

        bool        wasWindowResized() { return framebufferResized; }
        static void framebufferResizeCallback(GLFWwindow *handle, int width, int height);

	static Window *create(const window_props &props);

        bool framebufferResized = false;

private:
        void init(const window_props &props);
        void shutdown();

private:
        GLFWwindow *m_Window;
        // GraphicsContext* m_Context;

        struct window_data
        {
                const char  *title;
                unsigned int width, height;
                bool         VSync;

                eventCallbackFn eventCallback;
        };

        window_data m_data;
};

}  // namespace ic

#endif
