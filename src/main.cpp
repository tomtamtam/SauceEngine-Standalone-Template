#include "Core/StandaloneRuntime.h"
#include "ECS/Components.h"
#include "Render/IRenderer.h"
#include "Render/Shader.h"
#include "Input/KeyCodes.h"
#include "glm/ext/vector_float3.hpp"
#include <memory>

int main()
{
    auto runtime { std::make_shared<Sauce::StandaloneRuntime>() };
    runtime->renderer->InitWindow("Standalone", 800, 800, runtime->inputSystem);
    runtime->InitAssetSystem();

    Sauce::TransformComponent transform;
    transform.Translation = { 0, -2, 4 };
    Sauce::Camera cam { runtime->GetNewDefaultCam() };
    Sauce::Shader shader { "./res/shaders/Default.glsl" };

    runtime->renderer->SetShader(shader);

    while(!runtime->renderer->WindowShouldClose())
    {
        runtime->BeginFrame();

        glm::vec3 move { 0 };
        if(runtime->inputSystem->GetKeyDown(KEY_W))
        {
            move.z = 1;
        }
        if(runtime->inputSystem->GetKeyDown(KEY_S))
        {
            move.z = -1;
        }
        if(runtime->inputSystem->GetKeyDown(KEY_A))
        {
            move.x = 1;
        }
        if(runtime->inputSystem->GetKeyDown(KEY_D))
        {
            move.x = -1;
        }
        transform.Translate(move * -runtime->deltaTime);

        shader.SetUniform1f("u_Time", runtime->renderer->GetTime());

        runtime->RefreshCamSize(cam);
        runtime->renderer->Clear();

        runtime->renderer->Submit(transform, cam, *runtime->assetSystem->p_Meshes[1].mesh);

        runtime->renderer->Draw();

        runtime->EndFrame();
    }

    runtime->DeleteCam(cam);
    runtime->renderer->KillWindow();
}
