#pragma once
#include <vector>
#include <string>
#include <glm/glm.hpp>
#include <GL/glew.h>

#include "Scene.h"
#include "Controller.h"
#include "Light.h"
#include "ForestScene.h"
#include "Interaction.h"
#include "TargetGame.h"
#include "BezierScene.h"
#include "SolarSystem.h"

struct GLFWwindow;

class ShaderProgram;
class Model;

class Application{
public:

    Application();
    ~Application();

    bool init();
    void run();
    void cleanup();

private:
    bool initGLFW();
    bool initWindow(int w,int h,const std::string& t);
    bool initGLEW();
    bool createModels();

    void renderScene2Phong(Camera* cam);
    void renderSkybox(Camera* cam);
    void renderFrame(float dt);
    void setPhongCommon(ShaderProgram* prog, Camera* cam,
                        const glm::vec3& lightPos,
                        const glm::vec3& ambient);
    bool loadTextures();

    void initForestScene();
    void initTargetGame();
    void initBezierScene();
    void initScene1();
    void initScene2();
    void initScene4();

    void setAspectForAllScenes(float aspect);
    void onFramebufferResized(int fbw, int fbh);

    void handleMouseButton(int button, int action, int mods, double x, double y);

    

    GLFWwindow* window_ { nullptr };

    Scene scene1_, scene2_, scene3_, scene4_, scene5_, scene6_;
    int currentScene_ = 3;
    int prevScene_    = -1;

    Controller controller_;

    ShaderProgram *basicProg_{}, *lightPhong_{}, *lightPhongSolar_{}, *forestProg_{}, *skyboxProg_{}, *targetProg_{};

    Model *triModel_{}, *sphereModel_{}, *treeModel_{}, *bushModel_{}, *plainModel_{};
    Model *planetModel_{}; 
    Model *loginModel_{};
    Model *shrekModel_{}, *fionaModel_{}, *toiletModel_{}, *monkModel_{}, *skyboxModel_{};
    Model *formulaModel_{}; 

    Light light_;         

    bool flashlightOn_ = false;
    ForestSceneController forestScene_;
    GLuint grassTex_ = 0;
    GLuint sunTex_ = 0;
    GLuint moonTex_ = 0;
    GLuint mercuryTex_ = 0;
    GLuint venusTex_ = 0;
    GLuint earthTex_ = 0;
    GLuint marsTex_ = 0;
    GLuint jupiterTex_ = 0;
    GLuint saturnTex_ = 0;
    GLuint uranusTex_ = 0;
    GLuint neptuneTex_ = 0;
    GLuint shrekTex_ = 0;
    GLuint fionaTex_ = 0;
    GLuint toiletTex_ = 0;
    GLuint monkTex_ = 0;
    GLuint skyboxTex_ = 0;

    bool cleanedUp_ = false;

    SolarSystemController solarSystem_;
    TargetGameController targetGame_;
    BezierSceneController bezierScene_;

    SceneInteractor interactor_;

    int lastFbWidth_ = 0;
    int lastFbHeight_ = 0;
    bool rendering_ = false;
};
