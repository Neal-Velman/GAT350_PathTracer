#include "Renderer.h"
#include "Framebuffer.h"
#include "Camera.h"
#include "Ray.h"
#include "Scene.h"
#include "Sphere.h"
#include "Plane.h"
#include "Material.h"
#include "Random.h"

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/color_space.hpp>


#include <cstdlib>

int main(int argc, char* argv[])
{
    constexpr int WIDTH = 1600;
    constexpr int HEIGHT = 1200;
    constexpr float ASPECT_RATIO = (float)WIDTH / HEIGHT;

    Camera camera(ASPECT_RATIO);
    camera.SetView(glm::vec3{ 0,1,10 }, glm::vec3{ 0,0,-8 });

    Renderer renderer;

    Scene scene;

    if (!renderer.Initialize("Path Tracer", WIDTH, HEIGHT))
    {
        SDL_Log("Renderer initialization failed: %s", SDL_GetError());
        return 1;
    }

    Framebuffer framebuffer(renderer.GetRenderer(), WIDTH, HEIGHT);

    // add ground plane
    auto groundMaterial = std::make_shared<Lambertian>(glm::vec3{ 0.5f, 0.5f, 0.5f });
    scene.AddObject(std::make_unique<Plane>(glm::vec3{ 0.0f, -1.0f, 0.0f }, glm::vec3{ 0.0f, 1.0f, 0.0f }, groundMaterial));

    for (int a = -11; a < 11; a++)
    {
        for (int b = -11; b < 11; b++)
        {
            glm::vec3 position{ a + 0.9f * Random::GetFloat(), -0.3f, b + 0.9f * Random::GetFloat() };

            glm::vec3 largeSpherePosition{ 4.0f, 0.2f, 0.0f };

            if (glm::length(position - largeSpherePosition) > 0.9f)
            {
                std::shared_ptr<Material> sphereMaterial;

                // use random number for material type
                float chooseMaterial = Random::GetFloat();
                if (chooseMaterial < 0.7f)
                {
                    // diffuse/lambertian material
                    glm::vec3 albedo = glm::rgbColor(glm::vec3{ Random::GetFloat(0.0f, 360.0f), 1.0f, 1.0f });

                    sphereMaterial = std::make_shared<Lambertian>(albedo);
                }
                else if (chooseMaterial < 0.85f)
                {
                    // metal/reflective material
                    glm::vec3 albedo{
                        Random::GetFloat(0.5f, 1.0f),
                        Random::GetFloat(0.5f, 1.0f),
                        Random::GetFloat(0.5f, 1.0f)
                    };

                    float fuzz = Random::GetFloat(0.0f, 0.5f);
                    sphereMaterial = std::make_shared<Metal>(albedo, fuzz);
                }
                else if (chooseMaterial < 0.9f)
                {
                    // dielectric/clear material
                    glm::vec3 albedo = glm::rgbColor(glm::vec3{ Random::GetFloat(0.0f, 360.0f), 1.0f, 1.0f });

                    sphereMaterial = std::make_shared<Dielectric>(albedo, 1.0f);
                }
                else
                {
                    // emissive material (emits light)
                    glm::vec3 albedo = glm::rgbColor(glm::vec3{ Random::GetFloat(0.0f, 360.0f), 1.0f, 1.0f });

                    sphereMaterial = std::make_shared<Emissive>(albedo, Random::GetFloat(2.0f, 5.0f));
                }

                scene.AddObject(std::make_unique<Sphere>(position, 0.2f, sphereMaterial));
            }
        }
    }
    
    // create materials
    //std::shared_ptr<Material> red_material = std::make_shared<Lambertian>(glm::vec3{ 1, 0, 0 });
    //std::shared_ptr<Material> green_material = std::make_shared<Lambertian>(glm::vec3{ 0, 1, 0 });
    //std::shared_ptr<Material> cyan_material = std::make_shared<Lambertian>(glm::vec3{ 0, 1, 1 });
    std::shared_ptr<Material> blue_material = std::make_shared<Lambertian>(glm::vec3{ 0, 0, 1 });
    std::shared_ptr<Material> metal_material = std::make_shared<Metal>(glm::vec3{ 1, 1, 1 }, 0.1f);
    std::shared_ptr<Material> metal_material_fuzzy = std::make_shared<Metal>(glm::vec3{ 1, 1, 1 }, 0.9f);
    std::shared_ptr<Material> white_material = std::make_shared<Lambertian>(glm::vec3{ 1, 1, 1 });
    std::shared_ptr<Material> glass_material = std::make_shared<Dielectric>(glm::vec3{ 1, 1, 1 }, 1.0f);
    std::shared_ptr<Material> light_material = std::make_shared<Emissive>(glm::vec3{ 1, 1, 1 });

    // add scene objects
    
    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 0, 0, -5 }, 1.0f, metal_material));
    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ -2, 0, -7 }, 1.0f, blue_material));
    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 2, 0, -3 }, 1.0f, glass_material));
    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ -1, 0, -1, }, 0.5f, light_material));
    //scene.AddObject(std::make_unique<Plane>(glm::vec3{ 0, -1, 0, }, glm::vec3{ 0, 1, 0 }, white_material));
    

    //scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 0, 0, -5 }, 1.0f, glm::vec3{ 1, 0, 0 }));
    //scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 1, 0, -4 }, 1.0f, glm::vec3{ 0, 1, 0 }));
    //scene.AddObject(std::make_unique<Sphere>(glm::vec3{ -3, 0, -5 }, 2.0f, glm::vec3{ 0, 0, 1 }));
    //scene.AddObject(std::make_unique<Plane>(glm::vec3{ 0, -1, 0 }, glm::vec3{ 0, 1, 0 }, glm::vec3{ 0.5f }));
    
    scene.Render(framebuffer, camera, 200);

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

        //framebuffer.Clear();
        framebuffer.Update();
        renderer.Present(framebuffer.GetTexture());
    }

    return 0;
}