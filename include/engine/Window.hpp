#pragma once
#include <GLFW/glfw3.h>
#include <string> // Required for std::string

class Window {
public:
    Window(int width, int height, const char* title);
    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;
    ~Window();

    void show();
    void hide();
    void close();
    void fullscreen(bool fullscreen);

    static int get_width();
    static int get_height();
    void set_title(const std::string& newTitle);
    std::string get_title() const;

    void set_width(int w) { width = w; }
    void set_height(int h) { height = h; }

    GLFWwindow* get_handle() const { return handle; }

    void set_cursor_locked(bool locked);
    bool is_cursor_locked() const;

    bool should_close() const;

private:
    int width;
    int height;
    std::string title;
    bool cursorLocked = false;

    GLFWwindow* handle;
};