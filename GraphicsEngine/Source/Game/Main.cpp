#include "Engine.h"
#include "Renderer/Texture.h"

//#define RTT
#define POST_PROCESS

using namespace sr;

//UNIFORMS

Transform transform;

int main()
{
    SetWorkingDirectory("Assets");

    //INITIALIZE
    Engine::Get().Initialize();
    auto& renderer = Engine::Get().GetRenderer();

    auto colorTexture = std::make_shared<Texture>();
    colorTexture->Create(renderer.GetWidth(), renderer.GetHeight(), SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, SDL_GPU_TEXTUREUSAGE_COLOR_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER, renderer);

    Resources().AddResource("render_texture", colorTexture);

    auto depthTexture = std::make_shared<Texture>();
    depthTexture->Create(renderer.GetWidth(), renderer.GetHeight(),SDL_GPU_TEXTUREFORMAT_D32_FLOAT,SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET,renderer);

    

    Scene scene;
    //scene.Load("Scenes/scene-final.json");
    scene.Load("Scenes/scene-skybox-postprocess.json");
    

   

    //MAIN LOOP
    bool quit = false;
    while (!quit) {

        //UPDATE
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            Engine::Get().GetEditor().ProcessEvent(event);
            if (event.type == SDL_EVENT_QUIT) {
                quit = true;
            }
            if (Engine::Get().GetInput().GetKeyDown(SDL_SCANCODE_ESCAPE)) {
                quit = true;
            }
        }

        //ENGINE
        Engine::Get().Update();
        float dt = Engine::Get().GetTime().GetDeltaTime();
        float time = Engine::Get().GetTime().GetTime();

        //SCENE
        scene.Update(dt, Engine::Get().GetScreen().x, Engine::Get().GetScreen().y);
            
        //EDITOR
        Engine::Get().GetEditor().BeginFrame();
        Engine::Get().GetEditor().Update(scene);

        //RENDER
#ifdef RTT
            if (renderer.BeginFrame())
            {
                // render to texture
                scene.GetActorByName("CameraA")->SetActive(false);
                scene.GetActorByName("CameraB")->SetActive(true);
                scene.GetActorByName("RTTCube")->SetActive(false);

                renderer.BeginRenderPass(*colorTexture, *depthTexture);
                scene.Draw(renderer);
                Engine::Get().GetRenderer().EndRenderPass();

                // render to screen
                scene.GetActorByName("CameraA")->SetActive(true);
                scene.GetActorByName("CameraB")->SetActive(false);
                scene.GetActorByName("RTTCube")->SetActive(true);

                renderer.BeginRenderPass();
                scene.Draw(renderer);
                Engine::Get().GetRenderer().EndRenderPass();

                Engine::Get().GetEditor().Draw(renderer);
                renderer.EndFrame();
            }
#elif defined(POST_PROCESS)
        if (renderer.BeginFrame())
        {
            //render to texture
            renderer.BeginRenderPass(*colorTexture, *depthTexture);
            scene.Draw(renderer);
            renderer.EndRenderPass();

            //render to screen
            renderer.BeginRenderPass();
            scene.GetActorByName("PostProcess")->Draw(renderer);
            renderer.EndRenderPass();

            Engine::Get().GetEditor().Draw(renderer);
            renderer.EndFrame();
        }
#else
        if (renderer.BeginFrame())
        {
            renderer.BeginRenderPass();
            scene.Draw(renderer);

            renderer.EndRenderPass();
            Engine::Get().GetEditor().Draw(renderer);

            renderer.EndFrame();
        }
#endif
        }
        //SHUTDOWN
    Engine::Get().Shutdown();

        return 0;


    }

