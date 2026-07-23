// #ifndef DEMO_HPP
// #define DEMO_HPP

#include <app/Application.hpp>

int main()
{

    Application app;
    app.displayWindow("Host Application OpenGlWindow");


    app.startRendering();
    app.startVideoCapture();
    app.startObjectDetection();

    while (true)
    {}
    app.stopVideoCapture();

    app.stopRendering();
    // CleanUp
    app.destroyWindow();

    return 0;
}

// #endif