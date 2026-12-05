
#define GLFW_INCLUDE_NONE
#include <math.h>
#include <stdio.h>
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include "matrix.h"


//   gcc test.c glad/src/gl.c \-Iglad/include \-o test -lglfw -lGL -lm

int main(void)

{
    glfwInitHint(GLFW_PLATFORM, GLFW_PLATFORM_X11);
    //glfwSetErrorCallback(error_callback);
    printf("Starting GLFW...\n");

    if (!glfwInit()){ // initialize GLFW so must GLFW functions can be used, returns GLFW_FALSE and terminates program if fail.
        printf("GLFW initialisation failed!\n");
        return -1;
    }
    printf("GLFW initialised successfully!\n");


    GLFWwindow *window = glfwCreateWindow(640, 480, "My Title", NULL, NULL);
    if (!window){
        printf("window creation failed.");
        glfwTerminate();
        return 1;
    }
    printf("window created!");

    glfwMakeContextCurrent(window); //tell opengl which window to use

    if (!gladLoadGL(glfwGetProcAddress)){ // load all opengl functions
        printf("Failed to initialise GLAD!\n");
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }
    // --------------------------------------veriables
    float r = 0.2; float g = 0.7; float b = 1; // background color veriables


    
    while (!glfwWindowShouldClose(window)){ // main loop
        glfwPollEvents(); //processes events eg. clicking , scrolling (must be included otherwise OS will think the app is frozen)

        glClearColor(r, g, b, 1.0f); 
        rainbow(&r ,&g , &b, 0.01);
        glClear(GL_COLOR_BUFFER_BIT);
        glfwSwapBuffers(window);




    }

    
    glfwDestroyWindow(window); // destroy window once program is finished
    glfwTerminate(); // terminate before ending program
    return 0;
}

