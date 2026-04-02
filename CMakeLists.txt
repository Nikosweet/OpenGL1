cmake_minimum_required(VERSION 3.20)
project(laba2)

# Устанавливаем стандарт C++
set(CMAKE_CXX_STANDARD 17)

# Ищем пакеты OpenGL и GLUT
find_package(OpenGL REQUIRED)
find_package(GLUT REQUIRED)

# Добавляем исполняемый файл
add_executable(laba2 main.cpp)

# Связываем библиотеки (добавляем GLU)
target_link_libraries(laba2
        OpenGL::GL
        OpenGL::GLU  # ← добавляем GLU
        GLUT::GLUT
)

# Добавляем пути к заголовочным файлам
target_include_directories(laba2 PRIVATE
        ${OPENGL_INCLUDE_DIRS}
        ${GLUT_INCLUDE_DIRS}
)