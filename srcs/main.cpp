#include "Window.hpp"
#include "SceneView.hpp"
#include "StateRenderer.hpp"
#include "TriangleRenderer.hpp"
#include "PyramidRenderer.hpp"
#include <iostream>

int main()
{
    try {
        Window win("scop-42", 800, 600);

        SceneView        sceneView(win.width(), win.height());
        StateRenderer    renderer;
        TriangleRenderer triangle;
        PyramidRenderer  pyramid;

        renderer.setCamera(&sceneView.getCamera());
        renderer.registerObject(&triangle);
        renderer.registerObject(&pyramid);

        while (!win.shouldClose()) {
            win.pollEvents([&](const SDL_Event& e) {
                sceneView.handleEvent(e);
            });
            win.clear();
            renderer.draw();
            win.present();
        }
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
    return 0;
}
