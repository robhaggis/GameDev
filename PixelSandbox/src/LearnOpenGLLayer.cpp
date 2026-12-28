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
    
    m_Container = new Pixel::Cube(*m_AssetManager, "cube", "basicLighting", { "" });

    m_LightCube = new Pixel::Cube(*m_AssetManager, "cube", "flatColour", { "" });

    m_LightPos = glm::vec3{ 1.2f, 1.0f, 2.0f };
}

void LearnOpenGLLayer::OnUpdate(Pixel::WindowData* inputData)
{
    //Move Light
    m_LightPos.x = 1.0f + sin(inputData->elapsedTime) * 2.0f;
    m_LightPos.y = sin(inputData->elapsedTime / 2.0f) * 1.0f;
    //Render Container
    Pixel::RenderCommand containerRC;
    glm::mat4 transform = glm::mat4(1.0f);
    transform = glm::rotate(transform, 1.0f + sin(inputData->elapsedTime), glm::vec3(1, 0, 1));
    transform = glm::rotate(transform, sin(inputData->elapsedTime) / 2.0f, glm::vec3(0, 1, 1));
    transform = glm::translate(transform, glm::vec3{ 0, 0, 0 });
    containerRC.VAO = m_Container->m_VAO;
    containerRC.indicesCount = m_Container->m_IndicesCount;
    containerRC.shader = m_Container->m_Shader;
    containerRC.uniforms.push_back({ "model" ,transform });
    containerRC.uniforms.push_back({ "projection", m_Camera->getProjectionMatrix(Pixel::APP_WIDTH, Pixel::APP_HEIGHT) });
    containerRC.uniforms.push_back({ "view", m_Camera->GetViewMatrix() });
    containerRC.uniforms.push_back({ "objectColour", glm::vec3{ 1.0f, 0.5f, 0.31f } });
    containerRC.uniforms.push_back({ "lightColour", glm::vec3{ 1.0f, 1.0f, 1.0f } });
    containerRC.uniforms.push_back({ "lightPos" , m_LightPos });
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
    lightCubeRC.uniforms.push_back({ "colourIn", glm::vec3{ 1.0f, 1.0f, 1.0f } });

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

