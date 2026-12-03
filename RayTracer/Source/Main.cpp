#include "Renderer.h"
#include "Framebuffer.h"
#include "Camera.h"

#include <cstdlib>

glm::vec3 RayColor(const Ray& ray)
{
    // TODO: Normalize the ray direction.
    glm::vec3 normalized = glm::normalize(ray.direction);
    // TODO: Remap the vertical direction to a range of 0 to 1.
    float t = (normalized.y + 1) * 0.5;
    // TODO: Define the white and sky blue colors.
    glm::vec3 white{ 1,1,1 };
    glm::vec3 blue{ 0.5,0.7,1 };
    // TODO: Return the interpolated color.
    return glm::mix(white,blue,t);
}

int main(int argc, char* argv[])
{
    constexpr int WIDTH = 800;
    constexpr int HEIGHT = 600;

    float aspectRatio = static_cast<float>(WIDTH) / HEIGHT;

    Camera camera(aspectRatio);

    Renderer renderer;

    if (!renderer.Initialize("Path Tracer", WIDTH, HEIGHT))
    {
        SDL_Log("Renderer initialization failed: %s", SDL_GetError());
        return 1;
    }

    Framebuffer framebuffer(renderer.GetRenderer(), WIDTH, HEIGHT);

    bool quit = false;

    while (!quit)
    {
        SDL_Event event;

        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
                quit = true;

            if (event.type == SDL_EVENT_KEY_DOWN &&
                event.key.scancode == SDL_SCANCODE_ESCAPE)
                quit = true;
        }

        if (quit)
            break;

        // Clear the framebuffer to black.
        framebuffer.Clear();

        for (int y = 0; y < HEIGHT; y++)
        {
            for (int x = 0; x < WIDTH; x++)
            {
                // TODO: Convert pixel coordinates to UV coordinates.
                glm::vec2 uv{ (x + 0.5f) / WIDTH, 1 - ((y + 0.5f) / HEIGHT) };
                // TODO: Generate a ray using the camera.
                Ray r = camera.GetRay(uv);
                // TODO: Calculate the color returned by the ray.
                glm::vec3 color = RayColor(r);
                // TODO: Set the framebuffer pixel to the color.
                framebuffer.SetPixel(x, y, color);
            }
        }

        // Upload the pixel data to the SDL texture.
        framebuffer.Update();

        // Display the framebuffer texture.
        renderer.Present(framebuffer.GetTexture());
    }

    return 0;
}
