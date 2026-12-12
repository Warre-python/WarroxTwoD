#include "engine/Window.hpp"
#include "engine/Input.hpp"
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <string>

// Declaratie van de callback
void framebuffer_size_callback(GLFWwindow* window, int width, int height);

Window::Window(int width, int height, const char* title)
    : width(width), height(height), title(title), handle(nullptr) {

    std::cout << "Creating GLFW window: " << width << "x" << height << " - " << title << std::endl;

    if (!glfwInit()) {
        std::cout << "FATAL: Failed to initialize GLFW" << std::endl;
        return;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    handle = glfwCreateWindow(width, height, title, NULL, NULL);
    if (handle == NULL) {
        std::cout << "FATAL: Failed to create GLFW window. Terminating GLFW." << std::endl;
        glfwTerminate();
        return;
    }

    std::cout << "GLFW window created successfully. Handle: " << handle << std::endl;

    glfwMakeContextCurrent(handle); // Cruciaal voor OpenGL context!
    std::cout << "OpenGL context made current for handle: " << handle << std::endl;

    GLFWwindow* verify = glfwGetCurrentContext();
    std::cout << "Verification - Current context after glfwMakeContextCurrent: " << verify << std::endl;
    if (verify != handle) {
        std::cerr << "WARNING: Current context does not match window handle!" << std::endl;
    }

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "WARNING: Failed to initialize GLAD" << std::endl;
    } else {
        std::cout << "GLAD initialized successfully." << std::endl;
    }

    // Verify handle before initializing Input
    if (handle == NULL) {
        std::cout << "FATAL: Window handle is NULL before Input::initialize()" << std::endl;
        return;
    }

    // Initialiseer Input klasse
    Input::initialize(handle);
    std::cout << "Input system initialized." << std::endl;

    glfwSetWindowUserPointer(handle, this);
    int fbWidth = width, fbHeight = height;
    glfwGetFramebufferSize(handle, &fbWidth, &fbHeight);
    glViewport(0, 0, fbWidth, fbHeight);
    glfwGetWindowSize(handle, &this->width, &this->height);
    glfwSetFramebufferSizeCallback(handle, framebuffer_size_callback);


    std::cout << "Window initialization complete." << std::endl;
}

Window::~Window() {
    if (handle) {
        glfwDestroyWindow(handle);
    }
    glfwTerminate();
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
    Window* win = static_cast<Window*>(glfwGetWindowUserPointer(window));
    if (win) {
        win->set_width(width);
        win->set_height(height);
    }
}

void Window::set_cursor_locked(bool locked) {
    cursorLocked = locked;
    if (handle) {
        glfwSetInputMode(handle, GLFW_CURSOR, locked ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL);
    }
}

bool Window::is_cursor_locked() const {
    return cursorLocked;
}

void Window::show() {
    if (handle) glfwShowWindow(handle);
}

void Window::hide() {
    if (handle) glfwHideWindow(handle);
}

void Window::close() {
    if (handle) glfwSetWindowShouldClose(handle, GLFW_TRUE);
}

bool Window::should_close() const {
    if (!handle) return true;
    return glfwWindowShouldClose(handle);
}

void Window::fullscreen(bool fullscreen) {
    // Eventueel uitbreiden met monitor logica indien nodig
}

int Window::get_width() { 
    if (auto window = glfwGetCurrentContext()) {
        int w;
        glfwGetWindowSize(window, &w, nullptr);
        return w;
    }
    return 0;
}

int Window::get_height() { 
    if (auto window = glfwGetCurrentContext()) {
        int h;
        glfwGetWindowSize(window, nullptr, &h);
        return h;
    }
    return 0;
}
std::string Window::get_title() const { return title; }

void Window::set_title(const std::string& newTitle) {
    title = newTitle;
    if (handle) {
        glfwSetWindowTitle(handle, title.c_str());
    }
}