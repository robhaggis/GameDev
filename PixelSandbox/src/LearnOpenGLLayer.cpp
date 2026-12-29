#include "LearnOpenGLLayer.h"

LearnOpenGLLayer::LearnOpenGLLayer()
    :Layer("LearnOpenGL")
{
}

LearnOpenGLLayer::~LearnOpenGLLayer()
{
    OnDetach();
}

void LearnOpenGLLayer::OnAttach()
{
    InitCamera(glm::vec3{ -1.0f,0.5f,5.0f }, glm::vec3{ 0,1,0 }, glm::vec3{ 0,0,-1.0f });
    
    m_Container = new Pixel::Cube(*m_AssetManager, "cube", "basicLighting", { "container2", "container2_specular"});

    m_LightCube = new Pixel::Cube(*m_AssetManager, "cube", "flatColour", { "" });

    m_LightPos = glm::vec3{ 1.2f, 1.0f, 2.0f };
}

void LearnOpenGLLayer::OnUpdate(Pixel::WindowData* inputData)
{
    //Move Light
    f32 t = inputData->elapsedTime;
    m_LightPos.x = 1.0f + sin(t) * 2.0f;
    m_LightPos.y = sin(t / 2.0f) * 1.0f;

    //Render Container
    Pixel::RenderCommand containerRC;
    glm::mat4 transform = glm::mat4(1.0f);
    transform = glm::rotate(transform, 1.0f + sin(inputData->elapsedTime), glm::vec3(1, 0, 1));
    transform = glm::rotate(transform, sin(inputData->elapsedTime) / 2.0f, glm::vec3(0, 1, 1));
    transform = glm::translate(transform, glm::vec3{ 0, 0, 0 });
    containerRC.VAO = m_Container->m_VAO;
    containerRC.indicesCount = m_Container->m_IndicesCount;
    containerRC.shader = m_Container->m_Shader;
    containerRC.textureIDs = m_Container->m_Textures;
    
    //View Space Transformations
    containerRC.uniforms.push_back({ "model" ,transform });
    containerRC.uniforms.push_back({ "projection", m_Camera->getProjectionMatrix(Pixel::APP_WIDTH, Pixel::APP_HEIGHT) });
    containerRC.uniforms.push_back({ "view", m_Camera->GetViewMatrix() });

    //Lighting and Materials
  
    containerRC.uniforms.push_back({ "mat.diffuseTexture", 0 });
    containerRC.uniforms.push_back({ "mat.specularTexture", 1 });
    containerRC.uniforms.push_back({ "mat.specular", glm::vec3{0.5f, 0.5f, 0.5f }});
    containerRC.uniforms.push_back({ "mat.shininess", 32.0f });


    glm::vec3 lightColour{ 1.0f };
    //Disco Lighting
    //lightColour = glm::vec3{{
    //    0.2f + 0.8f * (0.5f + 0.5f * sin(t)),
    //    0.2f + 0.8f * (0.5f + 0.5f * sin(t + 2.094f)),
    //    0.2f + 0.8f * (0.5f + 0.5f * sin(t + 4.189f))
    //};

    glm::vec3 diffuseColour = lightColour * glm::vec3(1.0f);
    glm::vec3 ambientColour= diffuseColour * glm::vec3(1.0f);

    containerRC.uniforms.push_back({ "light.ambient", ambientColour });
    containerRC.uniforms.push_back({ "light.diffuse", diffuseColour });
    containerRC.uniforms.push_back({ "light.specular", glm::vec3{ 1.0f, 1.0f, 1.0f } });
    containerRC.uniforms.push_back({ "light.pos" , m_LightPos });
    containerRC.uniforms.push_back({ "viewPos", m_Camera->getCamPos() });
    m_Renderer->submit(containerRC);
      
    //Render LightCube
    Pixel::RenderCommand lightCubeRC;
    transform = glm::mat4(1.0f);
    transform = glm::translate(transform, m_LightPos);
    transform = glm::scale(transform, glm::vec3(0.2f));
    lightCubeRC.VAO = m_LightCube->m_VAO;
    lightCubeRC.indicesCount = m_LightCube->m_IndicesCount;
    lightCubeRC.shader = m_LightCube->m_Shader;
    lightCubeRC.uniforms.push_back({ "model" ,transform });
    lightCubeRC.uniforms.push_back({ "projection", m_Camera->getProjectionMatrix(Pixel::APP_WIDTH, Pixel::APP_HEIGHT) });
    lightCubeRC.uniforms.push_back({ "view", m_Camera->GetViewMatrix() });
    lightCubeRC.uniforms.push_back({ "colourIn", diffuseColour });

    m_Renderer->submit(lightCubeRC);

    //Send it!
    m_Renderer->flush();
}

void LearnOpenGLLayer::OnDetach()
{
    delete m_Container;
    delete m_LightCube;
}

void LearnOpenGLLayer::processInput(Pixel::WindowData* inputs)
{
    //keyPresses
    if (inputs->isKeyPressed[GLFW_KEY_UP])
    {
        
    }
    else if (inputs->isKeyPressed[GLFW_KEY_DOWN])
    {
        
    }

    //Mouse Click
    if (inputs->isMouseButtonJustPressed[GLFW_MOUSE_BUTTON_LEFT]) PIX_TRACE("LEFT Click");
    if (inputs->isMouseButtonJustPressed[GLFW_MOUSE_BUTTON_RIGHT]) PIX_TRACE("Right Click");
    if (inputs->isMouseButtonJustPressed[GLFW_MOUSE_BUTTON_MIDDLE]) PIX_TRACE("Party button!");
    
    //Camera Move
    if (inputs->isKeyPressed[GLFW_KEY_W])m_Camera->ProcessKeyboard(CameraMovement::FORWARD, inputs->deltaTime);
    if (inputs->isKeyPressed[GLFW_KEY_S])m_Camera->ProcessKeyboard(CameraMovement::BACKWARD, inputs->deltaTime);    
    if (inputs->isKeyPressed[GLFW_KEY_A]) m_Camera->ProcessKeyboard(CameraMovement::LEFT, inputs->deltaTime);
    if (inputs->isKeyPressed[GLFW_KEY_D])m_Camera->ProcessKeyboard(CameraMovement::RIGHT, inputs->deltaTime);
    if (inputs->isKeyPressed[GLFW_KEY_LEFT_SHIFT])m_Camera->ProcessKeyboard(CameraMovement::UP, inputs->deltaTime);
    if (inputs->isKeyPressed[GLFW_KEY_LEFT_CONTROL])m_Camera->ProcessKeyboard(CameraMovement::DOWN, inputs->deltaTime);
    
    //Camera Look
    m_Camera->ProcessMouseMovement(inputs->mouseXOffset, inputs->mouseYOffset);

    //Camera Zoom
    m_Camera->ProcessMouseScroll(inputs->mouseScrollOffset);
}

