#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include "Application.h"
#include "ShaderProgram.h"
#include "Model.h"
#include "DrawableObject.h"
#include "Translation.h"
#include "Scale.h"
#include "Rotation.h"
#include "Camera.h"
#include "Texture.h"
#include "SceneBuilder.h"
#include "RenderUtils.h"
#include "Interaction.h"

#include <initializer_list>
#include <cstdio>

#include "Models/sphere.h"
#include "Models/tree.h"
#include "Models/bushes.h"
#include "Models/plain.h"
#include "Models/triangle.h"

// ------------------------------------------------------------------
static constexpr float kScene2Fov = 60.0f;

Application::Application() {}
Application::~Application() { cleanup(); }

bool Application::init() {
    if (!initGLFW()) return false;
    if (!initWindow(1280, 720, "ZPG")) return false;
    if (!initGLEW()) return false;

    glEnable(GL_DEPTH_TEST);

    auto loadProgram = [](ShaderProgram*& slot, const char* vert, const char* frag) -> bool {
        slot = new ShaderProgram();
        if (!slot->loadFromFiles(vert, frag)) {
            delete slot;
            slot = nullptr;
            return false;
        }
        return true;
    };

    if (!loadProgram(basicProg_, "shaders/basic.vert",    "shaders/basic.frag") ||
        !loadProgram(lightPhong_, "shaders/lighting.vert", "shaders/phong.frag") ||
        !loadProgram(lightPhongSolar_, "shaders/lighting.vert", "shaders/phong.frag") ||
        !loadProgram(forestProg_, "shaders/lighting.vert", "shaders/blinn_ml.frag") ||
        !loadProgram(skyboxProg_, "shaders/skybox.vert", "shaders/skybox.frag") ||
        !loadProgram(targetProg_, "shaders/target.vert", "shaders/target.frag")) {
        fprintf(stderr, "Shader initialization failed.\n");
        return false;
    }

   
    if (!createModels()) return false;
    if (!loadTextures()) return false;

    glfwSetWindowUserPointer(window_, this);
    glfwSetFramebufferSizeCallback(window_, [](GLFWwindow* win, int FBW, int FBH){
        if (auto* app = static_cast<Application*>(glfwGetWindowUserPointer(win))) {
            app->onFramebufferResized(FBW, FBH);
        }
    });
    glfwSetWindowSizeCallback(window_, [](GLFWwindow* win, int, int){
        int fbw, fbh;
        glfwGetFramebufferSize(win, &fbw, &fbh);
        if (auto* app = static_cast<Application*>(glfwGetWindowUserPointer(win))) {
            app->onFramebufferResized(fbw, fbh);
        }
    });

    glfwSetKeyCallback(window_, [](GLFWwindow* win, int key, int, int action, int){
        auto* app = static_cast<Application*>(glfwGetWindowUserPointer(win));
        if (action==GLFW_PRESS){
            if (key==GLFW_KEY_1) app->currentScene_=1;
            if (key==GLFW_KEY_2) app->currentScene_=2;
            if (key==GLFW_KEY_3) app->currentScene_=3;
            if (key==GLFW_KEY_4) app->currentScene_=4;
            if (key==GLFW_KEY_5) app->currentScene_=5;
            if (key==GLFW_KEY_6) app->currentScene_=6;
            if (key==GLFW_KEY_7) app->currentScene_=7;
            if (key==GLFW_KEY_F) app->flashlightOn_ = !app->flashlightOn_;
            if (key==GLFW_KEY_ESCAPE) glfwSetWindowShouldClose(win, GL_TRUE);
        }
    });

    interactor_.configure(window_);

    glfwSetMouseButtonCallback(window_, [](GLFWwindow* win, int button, int action, int mods){
        auto* app = static_cast<Application*>(glfwGetWindowUserPointer(win));
        double x,y; glfwGetCursorPos(win,&x,&y);
        app->controller_.onMouseButton(button, action, x, y);
        app->handleMouseButton(button, action, mods, x, y);
    });

    int fbw, fbh; glfwGetFramebufferSize(window_, &fbw, &fbh);
    onFramebufferResized(fbw, fbh);

    scene2_.getCamera()->setFov(kScene2Fov); 

    initScene1();
    initScene2();
    initForestScene();
    initScene4();
    initTargetGame();
    initBezierScene();


    light_.setPosition({0,0,0});


    return true;
}

void Application::setAspectForAllScenes(float aspect) {
    scene1_.getCamera()->setAspect(aspect);
    scene2_.getCamera()->setAspect(aspect);
    scene3_.getCamera()->setAspect(aspect);
    scene4_.getCamera()->setAspect(aspect);
    scene5_.getCamera()->setAspect(aspect);
    scene6_.getCamera()->setAspect(aspect);

}

void Application::onFramebufferResized(int fbw, int fbh) {
    const int width = (fbw > 0) ? fbw : 1;
    const int height = (fbh > 0) ? fbh : 1;
    glViewport(0, 0, width, height);

    if (width == lastFbWidth_ && height == lastFbHeight_) {
        return; 
    }
    lastFbWidth_ = width;
    lastFbHeight_ = height;
    const float aspect = static_cast<float>(width) / static_cast<float>(height);
    setAspectForAllScenes(aspect);
}

void Application::initScene1() {
    if (!basicProg_ || !triModel_) return;
    basicProg_->setCamera(scene1_.getCamera());
    scene1_.getCamera()->attach(basicProg_);
    scene_builder::BuildTriangleScene(scene1_, triModel_, basicProg_);
}

void Application::initScene2() {
    if (!lightPhong_ || !sphereModel_) return;
    lightPhong_->fetchCommonUniforms();
    lightPhong_->setCamera(scene2_.getCamera());
    scene2_.getCamera()->attach(lightPhong_);
    scene_builder::BuildSphereCrossScene(scene2_, sphereModel_, lightPhong_);
    light_.attach(lightPhong_);
}

void Application::initForestScene() {
    if (!forestProg_ || !lightPhong_ || !basicProg_) return;

    forestProg_->fetchCommonUniforms();
    forestProg_->setCamera(scene3_.getCamera());
    scene3_.getCamera()->attach(forestProg_);

    ForestSceneConfig forestConfig;
    forestConfig.scene = &scene3_;
    forestConfig.camera = scene3_.getCamera();
    forestConfig.sharedLight = &light_;
    forestConfig.vegetationShader = forestProg_;
    forestConfig.groundShader = forestProg_;
    forestConfig.basicShader = basicProg_;
    forestConfig.treeModel = treeModel_;
    forestConfig.bushModel = bushModel_;
    forestConfig.plainModel = plainModel_;
    forestConfig.sphereModel = sphereModel_;
    forestConfig.shrekModel = shrekModel_;
    forestConfig.fionaModel = fionaModel_;
    forestConfig.toiletModel = toiletModel_;
    forestConfig.monkModel = monkModel_;
    forestConfig.grassTexture = grassTex_;
    forestConfig.shrekTexture = shrekTex_;
    forestConfig.fionaTexture = fionaTex_;
    forestConfig.toiletTexture = toiletTex_;
    forestConfig.monkTexture = monkTex_;
    forestScene_.initialize(forestConfig);
}

void Application::initScene4() {
    if (!lightPhongSolar_ || !planetModel_) return;
    lightPhongSolar_->fetchCommonUniforms();
    lightPhongSolar_->setCamera(scene4_.getCamera());
    scene4_.getCamera()->attach(lightPhongSolar_);
    light_.attach(lightPhongSolar_);
    SolarSystemConfig cfg{};
    cfg.planetModel = planetModel_;
    cfg.loginModel  = loginModel_;
    cfg.shader = lightPhongSolar_;
    cfg.light = &light_;
    cfg.camera = scene4_.getCamera();
    cfg.sunTex = sunTex_;
    cfg.moonTex = moonTex_;
    cfg.mercuryTex = mercuryTex_;
    cfg.venusTex = venusTex_;
    cfg.earthTex = earthTex_;
    cfg.marsTex = marsTex_;
    cfg.jupiterTex = jupiterTex_;
    cfg.saturnTex = saturnTex_;
    cfg.uranusTex = uranusTex_;
    cfg.neptuneTex = neptuneTex_;
    solarSystem_.initialize(cfg);
}

void Application::initTargetGame() {
    if (!targetProg_ || !shrekModel_ || !fionaModel_ || !plainModel_) return;
    TargetGameConfig gameCfg;
    gameCfg.scene = &scene5_;
    gameCfg.camera = scene5_.getCamera();
    gameCfg.window = window_;
    gameCfg.shader = targetProg_;
    gameCfg.normalModel = shrekModel_;
    gameCfg.bonusModel = fionaModel_;
    gameCfg.groundModel = plainModel_;
    gameCfg.groundTexture = grassTex_;
    gameCfg.normalTexture = shrekTex_;
    gameCfg.bonusTexture = fionaTex_;
    targetGame_.initialize(gameCfg);
}

void Application::initBezierScene() {
    if (!forestProg_ || !plainModel_ || !sphereModel_ || !formulaModel_) return;
    BezierSceneConfig curveCfg;
    curveCfg.scene = &scene6_;
    curveCfg.camera = scene6_.getCamera();
    curveCfg.shader = forestProg_;
    curveCfg.vehicleModel = formulaModel_;
    curveCfg.groundModel = plainModel_;
    curveCfg.pointModel = sphereModel_;
    curveCfg.groundTexture = grassTex_;
    curveCfg.window = window_;
    bezierScene_.initialize(curveCfg);

    scene6_.getCamera()->attach(forestProg_);
}

bool Application::initGLFW(){
    glfwSetErrorCallback([](int, const char* d){ fputs(d, stderr); });
    return glfwInit()==GL_TRUE;
}

bool Application::initWindow(int w,int h,const std::string& t){
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR,3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR,3);
    glfwWindowHint(GLFW_OPENGL_PROFILE,GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT,GL_TRUE); // needed on macOS
    glfwWindowHint(GLFW_STENCIL_BITS, 8); // request 8-bit stencil buffer for picking
    window_ = glfwCreateWindow(w,h,t.c_str(),nullptr,nullptr);
    if(!window_){ glfwTerminate(); return false; }
    glfwMakeContextCurrent(window_); glfwSwapInterval(1); return true;
}

bool Application::initGLEW(){
    glewExperimental=GL_TRUE; return glewInit()==GLEW_OK;
}

bool Application::createModels(){
    triModel_    = new Model(Model::createPosColor6(triangle, sizeof(triangle)));
    sphereModel_ = new Model(Model::createPosNorm6(sphere,  sizeof(sphere)));
    treeModel_   = new Model(Model::createPosNorm6(tree,    sizeof(tree)));
    bushModel_   = new Model(Model::createPosNorm6(bushes,  sizeof(bushes)));
    plainModel_  = new Model(Model::createPosNormTex8(plain, sizeof(plain)));

    try {
        planetModel_    = new Model(Model::fromOBJ("planet.obj"));
        loginModel_     = new Model(Model::fromOBJ("login.obj"));
        formulaModel_   = new Model(Model::fromOBJ("formula1.obj"));
        shrekModel_     = new Model(Model::fromOBJ("shrek/shrek.obj"));
        fionaModel_     = new Model(Model::fromOBJ("shrek/fiona.obj"));
        toiletModel_    = new Model(Model::fromOBJ("shrek/toiled.obj"));
        monkModel_      = new Model(Model::fromOBJ("monk.obj"));
        skyboxModel_    = new Model(Model::fromOBJ("sky/skybox.obj"));
    } catch (const std::exception& e) {
        fprintf(stderr, "OBJ load failed: %s\n", e.what());
    }

    return triModel_ && sphereModel_ && treeModel_ && bushModel_ && plainModel_
        && planetModel_ && formulaModel_
        && shrekModel_ && fionaModel_ && toiletModel_ && skyboxModel_;
}

bool Application::loadTextures(){
    auto loadTexture = [](const char* path) -> GLuint {
        GLuint tex = CreateTexture2D(path, /*flipY*/true, /*mips*/true);
        if (!tex) {
            fprintf(stderr, "Failed to load texture: %s\n", path);
        } else {
            fprintf(stdout, "Loaded texture: %s (id=%u)\n", path, tex);
        }
        return tex;
    };

    grassTex_   = loadTexture("assets/grass.png");
    sunTex_     = loadTexture("assets/2k_sun.jpg");
    moonTex_    = loadTexture("assets/2k_moon.jpg");
    mercuryTex_ = loadTexture("assets/2k_mercury.jpg");
    venusTex_   = loadTexture("assets/2k_venus_surface.jpg");
    earthTex_   = loadTexture("assets/2k_earth_daymap.jpg");
    marsTex_    = loadTexture("assets/2k_mars.jpg");
    jupiterTex_ = loadTexture("assets/2k_jupiter.jpg");
    saturnTex_  = loadTexture("assets/2k_saturn.jpg");
    uranusTex_  = loadTexture("assets/2k_uranus.jpg");
    neptuneTex_ = loadTexture("assets/2k_neptune.jpg");
    shrekTex_   = loadTexture("assets/shrek/shrek.png");
    fionaTex_   = loadTexture("assets/shrek/fiona.png");
    toiletTex_  = loadTexture("assets/shrek/toiled.jpg");
    monkTex_    = loadTexture("assets/monk.png");

    skyboxTex_ = CreateCubemapTexture(
        "assets/sky/cubemap/posx.jpg",
        "assets/sky/cubemap/negx.jpg",
        "assets/sky/cubemap/posy.jpg",
        "assets/sky/cubemap/negy.jpg",
        "assets/sky/cubemap/posz.jpg",
        "assets/sky/cubemap/negz.jpg",
        /*flipY*/false);

 
    return grassTex_ && sunTex_ && moonTex_
        && shrekTex_ && fionaTex_ && toiletTex_ && monkTex_ && skyboxTex_;
}


void Application::run(){
    double last=glfwGetTime();
    while(!glfwWindowShouldClose(window_)){
        double now=glfwGetTime(); float dt=float(now-last); last=now;

        int fbw = 0, fbh = 0;
        glfwGetFramebufferSize(window_, &fbw, &fbh);
        onFramebufferResized(fbw, fbh);

        Camera* cam = scene1_.getCamera();
        switch(currentScene_){
            case 1: cam=scene1_.getCamera(); glClearColor(0.08f,0.08f,0.10f,1); break;
            case 2: cam=scene2_.getCamera(); glClearColor(0.12f,0.05f,0.05f,1); break;
            case 3: cam=scene3_.getCamera(); glClearColor(0.01f,0.01f,0.015f,1); break;
            case 4: cam=scene4_.getCamera(); glClearColor(0.02f,0.02f,0.03f,1); break;
            case 5: cam=scene5_.getCamera(); glClearColor(0.07f,0.07f,0.07f,1); break;
            case 6: cam=scene6_.getCamera(); glClearColor(0.05f,0.07f,0.10f,1); break;
            default: break;
        }

        if (currentScene_!=prevScene_){
            cam->setPosition({0,0,3});
            cam->lookAt({0,0,0});
            if (currentScene_==5) {
                cam->setPosition({0.0f, 6.0f, 12.0f});
                cam->lookAt({0.0f, 0.5f, 0.0f});
            } else if (currentScene_==6) {
                cam->setPosition({-8.0f, 9.0f, 20.0f});
                cam->lookAt({0.0f, 0.0f, 0.0f});
            } else if (currentScene_==3) {
                cam->setPosition({0.0f, 5.0f, 8.0f}); 
                cam->lookAt({0.0f, 0.0f, 0.0f});
            }
            if ((currentScene_ == 3 || currentScene_ == 6) && forestProg_) {
                forestProg_->setCamera(cam);
            }
            prevScene_=currentScene_;
        }

        controller_.update(window_, *cam, dt);
        if (currentScene_==3) forestScene_.update(dt); 
        if (currentScene_==4) solarSystem_.update(dt);   
        if (currentScene_==5) targetGame_.update(dt);  
        if (currentScene_==6) bezierScene_.update(dt); 

        glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT|GL_STENCIL_BUFFER_BIT);

        if (currentScene_==1) {
            scene1_.render();

        } else if (currentScene_==2) {
            renderScene2Phong(cam);

        } else if (currentScene_==3) {
            renderSkybox(cam);
            glClear(GL_DEPTH_BUFFER_BIT);
            forestScene_.render(flashlightOn_);
        } else if (currentScene_==4) {
            solarSystem_.render();

        } else if (currentScene_==5) {
            scene5_.render();
        } else if (currentScene_==6) {
            bezierScene_.render();
        }
        glfwSwapBuffers(window_); glfwPollEvents();
    }
}

void Application::cleanup(){
    if (cleanedUp_) return;
    cleanedUp_ = true;

    auto detach=[&](ShaderProgram* sp){
        if(!sp) return;
        scene1_.getCamera()->detach(sp);
        scene2_.getCamera()->detach(sp);
        scene3_.getCamera()->detach(sp);
        scene4_.getCamera()->detach(sp);
        scene5_.getCamera()->detach(sp);
        scene6_.getCamera()->detach(sp);
        light_.detach(sp);
    };
    detach(basicProg_);
    detach(lightPhong_);
    detach(lightPhongSolar_);
    detach(forestProg_);
    detach(skyboxProg_);
    detach(targetProg_);

    forestScene_.shutdown();

    delete basicProg_; delete lightPhong_; delete lightPhongSolar_;
    delete forestProg_; delete skyboxProg_; delete targetProg_;
    delete triModel_; delete sphereModel_; delete treeModel_; delete bushModel_; delete plainModel_; delete skyboxModel_;
    delete planetModel_; planetModel_ = nullptr;
    delete loginModel_; loginModel_ = nullptr;
    delete formulaModel_; formulaModel_ = nullptr;
    delete shrekModel_; shrekModel_ = nullptr;
    delete fionaModel_; fionaModel_ = nullptr;
    delete toiletModel_; toiletModel_ = nullptr;
    delete monkModel_; monkModel_ = nullptr;

    auto deleteTexture = [](GLuint& tex){
        if (tex) {
            glDeleteTextures(1, &tex);
            tex = 0;
        }
    };
    deleteTexture(grassTex_);
    deleteTexture(sunTex_);
    deleteTexture(moonTex_);
    deleteTexture(mercuryTex_);
    deleteTexture(venusTex_);
    deleteTexture(earthTex_);
    deleteTexture(marsTex_);
    deleteTexture(jupiterTex_);
    deleteTexture(saturnTex_);
    deleteTexture(uranusTex_);
    deleteTexture(neptuneTex_);
    deleteTexture(shrekTex_);
    deleteTexture(fionaTex_);
    deleteTexture(toiletTex_);
    deleteTexture(monkTex_);
    deleteTexture(skyboxTex_);

    if (window_) { glfwDestroyWindow(window_); glfwTerminate(); window_=nullptr; }
}

void Application::handleMouseButton(int button, int action, int mods, double x, double y) {
    if (currentScene_ == 5) {
       
        targetGame_.handleMouseButton(button, action, mods, x, y); 
        return;
    }
    if (currentScene_ == 6) {
        bezierScene_.handleMouseButton(button, action, mods, x, y);
        return;
    }

    Scene* activeScene = &scene1_;
    Camera* cam = scene1_.getCamera();
    switch(currentScene_) {
        case 1: activeScene = &scene1_; cam = scene1_.getCamera(); break;
        case 2: activeScene = &scene2_; cam = scene2_.getCamera(); break;
        case 3: activeScene = &scene3_; cam = scene3_.getCamera(); break;
        case 4: activeScene = &scene4_; cam = scene4_.getCamera(); break;
        default: break;
    }
    interactor_.onMouseButton(button, action, mods, x, y, activeScene, cam);
}
