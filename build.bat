echo Start buildling...

@echo off
g++ -o calculator.exe main.cpp Calculator.cpp imgui/*.cpp imgui/backends/imgui_impl_glfw.cpp imgui/backends/imgui_impl_opengl3.cpp -I. -Iimgui -Iimgui/backends -lglfw3 -lopengl32 -lgdi32 -limm32 -std=c++17 -O2

echo Build complete! Run calculator.exe