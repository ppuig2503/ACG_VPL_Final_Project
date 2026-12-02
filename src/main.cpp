//UPF - ACG - 2026_27
#include <iostream>
#include <algorithm>
#include <string_view>

#include "core/film.h"
#include "core/matrix4x4.h"
#include "core/ray.h"
#include "core/utils.h"
#include "core/scene.h"


#include "shapes/sphere.h"
#include "shapes/infiniteplan.h"

#include "cameras/ortographic.h"
#include "cameras/perspective.h"

#include "shaders/intersectionshader.h"
#include "shaders/depthshader.h"
#include "shaders/normalshader.h"
#include "shaders/whittedshader.h"
#include "shaders/directshader.h"
#include "shaders/areashader.h"
#include "shaders/pptshader.h"
#include "shaders/neeshader.h"
#include "shaders/vplshader.h"

#include "materials/phong.h"
#include "materials/emissive.h"
#include "materials/mirror.h"
#include "materials/transmissive.h"

#include <chrono>

using namespace std::chrono;



void buildSceneCornellBox(Camera*& cam, Film*& film,
    Scene myScene, bool useGlassSphere = true)
{
    /* **************************** */
/* Declare and place the camera */
/* **************************** */
    Matrix4x4 cameraToWorld = Matrix4x4::translate(Vector3D(0, 0, -3));
    double fovDegrees = 60;
    double fovRadians = Utils::degreesToRadians(fovDegrees);
    cam = new PerspectiveCamera(cameraToWorld, fovRadians, *film);

    /* ********* */
    /* Materials */
    /* ********* */
    Material* redDiffuse = new Phong(Vector3D(0.7, 0.2, 0.3), Vector3D(0, 0, 0), 100);
    Material* greenDiffuse = new Phong(Vector3D(0.2, 0.7, 0.3), Vector3D(0, 0, 0), 100);
    Material* greyDiffuse = new Phong(Vector3D(0.8, 0.8, 0.8), Vector3D(0, 0, 0), 100);
    Material* blueGlossy_20 = new Phong(Vector3D(0.2, 0.3, 0.5), Vector3D(0.8, 0.7, 0.5), 20);
    Material* blueGlossy_80 = new Phong(Vector3D(0.2, 0.3, 0.5), Vector3D(0.8, 0.7, 0.5), 80);
    Material* cyandiffuse = new Phong(Vector3D(0.2, 0.8, 0.8), Vector3D(0, 0, 0), 100);

    Material* emissive = new Emissive(Vector3D(25, 25, 25), Vector3D(0.5));

    //Task 5.3
    Material* mirror = new Mirror();
    //Task 5.4
    Material* transmissive = new Transmissive(0.7);


    /* ******* */
    /* Objects */
    /* ******* */
    double offset = 3.0;
    Matrix4x4 idTransform;
    // Construct the Cornell Box
    Shape* leftPlan = new InfinitePlan(Vector3D(-offset - 1, 0, 0), Vector3D(1, 0, 0), redDiffuse);
    Shape* rightPlan = new InfinitePlan(Vector3D(offset + 1, 0, 0), Vector3D(-1, 0, 0), greenDiffuse);
    Shape* topPlan = new InfinitePlan(Vector3D(0, offset, 0), Vector3D(0, -1, 0), greyDiffuse);
    Shape* bottomPlan = new InfinitePlan(Vector3D(0, -offset, 0), Vector3D(0, 1, 0), greyDiffuse);
    Shape* backPlan = new InfinitePlan(Vector3D(0, 0, 3 * offset), Vector3D(0, 0, -1), greyDiffuse);
    Shape* square_emissive = new Square(Vector3D(-1.0, 3.0, 3.0), Vector3D(2.0, 0.0, 0.0), Vector3D(0.0, 0.0, 2.0), Vector3D(0.0, -1.0, 0.0), emissive);

    myScene.AddObject(leftPlan);
    myScene.AddObject(rightPlan);
    myScene.AddObject(topPlan);
    myScene.AddObject(bottomPlan);
    myScene.AddObject(backPlan);
    myScene.AddObject(square_emissive);


    // Place the Spheres and square inside the Cornell Box
    double radius = 1;
    Matrix4x4 sphereTransform1;
    sphereTransform1 = Matrix4x4::translate(Vector3D(1.5, -offset + radius, 6));
    Shape* s1 = new Sphere(radius, sphereTransform1, blueGlossy_20);

    Matrix4x4 sphereTransform2;
    sphereTransform2 = Matrix4x4::translate(Vector3D(-1.5, -offset + 3 * radius, 4));
    Shape* s2 = new Sphere(radius, sphereTransform2, useGlassSphere ? transmissive : blueGlossy_80);

	Shape* square = new Square(Vector3D(offset + 0.999, -offset - 0.2, 3.0), Vector3D(0.0, 4.0, 0.0), Vector3D(0.0, 0.0, 2.0), Vector3D(-1.0, 0.0, 0.0), mirror); // mirror for it to be a mirror, cyandiffuse for it to be a diffuse square

    myScene.AddObject(s1);
    myScene.AddObject(s2);
    myScene.AddObject(square);
    //PointLightSource* myPointLight = new PointLightSource(Vector3D(0, 2.5, 3.0), Vector3D(2.0));
    //myScene.AddPointLight(myPointLight);
}


void buildSceneSphere(Camera*& cam, Film*& film,
    Scene myScene)
{
    /* **************************** */
      /* Declare and place the camera */
      /* **************************** */
      // By default, this gives an ID transform
      //  which means that the camera is located at (0, 0, 0)
      //  and looking at the "+z" direction
    Matrix4x4 cameraToWorld;
    double fovDegrees = 60;
    double fovRadians = Utils::degreesToRadians(fovDegrees);
    cam = new PerspectiveCamera(cameraToWorld, fovRadians, *film);


    /* ************************** */
    /* DEFINE YOUR MATERIALS HERE */
    /* ************************** */
    Material* green_100 = new Phong(Vector3D(0.2, 0.7, 0.3), Vector3D(0.2, 0.6, 0.2), 50);

    // Define and place a sphere
    Matrix4x4 sphereTransform1;
    sphereTransform1 = sphereTransform1.translate(Vector3D(-1.25, 0.5, 4.0));
    Shape* s1 = new Sphere(1.0, sphereTransform1, green_100);

    // Define and place a sphere
    Matrix4x4 sphereTransform2;
    sphereTransform2 = sphereTransform2.translate(Vector3D(1.25, 0.0, 6));
    Shape* s2 = new Sphere(1.25, sphereTransform2, green_100);

    // Define and place a sphere
    Matrix4x4 sphereTransform3;
    sphereTransform3 = sphereTransform3.translate(Vector3D(1.0, -0.75, 3.5));
    Shape* s3 = new Sphere(0.25, sphereTransform3, green_100);

    // Store the objects in the object list
    myScene.AddObject(s1);
    myScene.AddObject(s2);
    myScene.AddObject(s3);
   
}

void raytrace(Camera* &cam, const Shader* shader, Film* &film,
              std::vector<Shape*>* &objectsList, std::vector<LightSource*>* &lightSourceList,
              int spp = 256, size_t tileSize = 4)
{
    size_t resX = film->getWidth();
    size_t resY = film->getHeight();

    // Main raytracing loop
    // Out-most loop invariant: we have rendered lin lines

    const auto* vplShader = dynamic_cast<const VplShader*>(shader);
    for (size_t tileY = 0; tileY < resY; tileY += tileSize)
    {
        double progress = (double)tileY / double(resY);
        Utils::printProgress(progress);

        for (size_t tileX = 0; tileX < resX; tileX += tileSize) {
            if (vplShader)
                vplShader->beginVisibilityTile();
            for (size_t lin = tileY; lin < std::min(tileY + tileSize, resY); ++lin) {
                for (size_t col = tileX; col < std::min(tileX + tileSize, resX); ++col) {
                    const double x = (col + 0.5) / resX;
                    const double y = (lin + 0.5) / resY;
                    Vector3D pixelColor(0.0);
                    for (int sample = 0; sample < spp; ++sample) {
                        Ray cameraRay = cam->generateRay(x, y);
                        pixelColor += shader->computeColor(cameraRay, *objectsList, *lightSourceList);
                    }
                    pixelColor /= spp;
                    film->setPixelValue(col, lin, pixelColor);
                }
            }
        }
    }


}


//------------TASK 1---------------------//
void PaintImage(Film* film)
{
    unsigned int sizeBar = 40;

    size_t resX = film->getWidth();
    size_t resY = film->getHeight();

    // Main Image Loop
    for (size_t lin = 0; lin < resY; lin++)
    {
        // Show progression
        if (lin % (resY / sizeBar) == 0)
            std::cout << ".";

        for (size_t col = 0; col < resX; col++)
        { 
           Vector3D color = Vector3D((double)col / resX, (double)lin / resY, 0);
           film->setPixelValue(col, lin, color);
        }
    }
}

// ------------------------- Render configuration -------------------------
// 1. Pick a preset in defaultMode to change what runs from the IDE.
//    From a terminal, pass a preset as the first argument to override it.
// 2. For a custom run, select --custom and edit customSettings below.
// 3. Rebuild in Release after editing this block. Use --show-config [preset]
//    to inspect the effective settings without launching a render.
// 4. Run from the directory where you want output.bmp and output.exr saved.
//    Copy both files before running again if you want to keep the previous render.
namespace
{
    enum class Integrator { Vpl, Nee, Ppt };

    struct RenderSettings
    {
        Integrator integrator = Integrator::Vpl;
        bool useGlassSphere = false;  // false: blueGlossy_80, true: original glass.
        size_t width = 720;
        size_t height = 512;
        int spp = 32;                  // Camera evaluations averaged per pixel.
        size_t cameraDepth = 4;        // Depths 0 through cameraDepth - 1 can shade.
        int lightPaths = 250;          // VPL only. One path can deposit several VPLs.
        int lightDepth = 4;            // VPL only. Max surface hits per emitted path.
        double maxGeometry = 0.1;      // VPL only. Clamp on the indirect geometry term.
        bool groupVisibility = false; // VPL only. Share shadow tests at primary hits.
        size_t tileSize = 4;           // Screen tile width/height in pixels.
        double groupDistance = 0.15;  // Max world-space distance to the representative.
        double groupNormalDot = 0.99; // Minimum dot product between their normals.
        bool compareVisibility = false; // VPL only. Run exact then grouped, reusing VPLs.
        bool saveImages = true;         // Ordinary renders and the NEE pilot.
    };

    constexpr std::string_view defaultMode = "--reduced-spp";
    constexpr RenderSettings customSettings{
        .integrator = Integrator::Vpl, // Choose Vpl, Nee or Ppt.
        .useGlassSphere = false,
        .width = 720,
        .height = 512,
        .spp = 32,
        .cameraDepth = 4,
        .lightPaths = 250,
        .lightDepth = 4,
        .maxGeometry = 0.1,
        .groupVisibility = true,
        .tileSize = 4,
        .groupDistance = 0.15,
        .groupNormalDot = 0.99,
        .compareVisibility = false,
        .saveImages = true,
    };

    bool selectSettings(std::string_view mode, RenderSettings& settings)
    {
        // Tests 1 through 7. Presets start with the defaults in RenderSettings.
        if (mode == "--exact-visibility") {
            // Test 1 uses the default exact VPL configuration.
        } else if (mode == "--nee") {
            settings.integrator = Integrator::Nee;
            settings.spp = 2300; // Test 2. Calibrated against the measured time of test 1.
        } else if (mode == "--grouped-visibility") {
            settings.groupVisibility = true; // Test 3.
        } else if (mode == "--compare-visibility") {
            settings.width = 180; // Test 4. Compare the same list of VPLs, indirect only.
            settings.height = 128;
            settings.spp = 1;
            settings.lightPaths = 1024;
            settings.compareVisibility = true;
        } else if (mode == "--test-5" || mode == "--test-6") {
            settings.integrator = mode == "--test-5" ? Integrator::Ppt : Integrator::Nee;
            settings.useGlassSphere = true;
            settings.spp = 4096; // Starting point for the caustic comparison.
        } else if (mode == "--test-7") {
            settings.useGlassSphere = true; // Exact VPLs with the original glass sphere.
        } else if (mode == "--reduced-paths") {
            settings.lightPaths = 125;
            settings.groupVisibility = true;
        } else if (mode == "--reduced-spp" || mode == "--reduced-vpl") {
            settings.spp = 16;
            settings.groupVisibility = true;
        } else if (mode == "--nee-pilot") {
            settings.integrator = Integrator::Nee;
            settings.spp = 32;
            settings.saveImages = false;
        } else if (mode == "--custom") {
            settings = customSettings;
        } else {
            return false;
        }
        return true;
    }

    void printUsage()
    {
        std::cout << "Usage: ACG [preset] or ACG --show-config [preset]\n"
                  << "Default preset: " << defaultMode << "\n"
                  << "  --exact-visibility    Test 1: exact VPLs, glossy sphere\n"
                  << "  --nee                 Test 2: NEE, glossy sphere, 2300 SPP\n"
                  << "  --grouped-visibility  Test 3: grouped VPLs, glossy sphere\n"
                  << "  --compare-visibility  Test 4: paired indirect-light benchmark\n"
                  << "  --test-5              Test 5: pure path tracing with glass, 4096 SPP\n"
                  << "  --test-6              Test 6: NEE with glass, 4096 SPP\n"
                  << "  --test-7              Test 7: exact VPLs with glass\n"
                  << "  --reduced-paths       Grouped VPLs with 125 paths and 32 SPP\n"
                  << "  --reduced-spp         Grouped VPLs with 250 paths and 16 SPP\n"
                  << "  --nee-pilot           NEE at 32 SPP, timing only\n"
                  << "  --custom              Use customSettings in src/main.cpp\n";
    }
}

int main(int argc, char* argv[])
{
    const std::string_view argument = argc > 1 ? argv[1] : defaultMode;
    if (argument == "--help") {
        printUsage();
        return 0;
    }
    const bool showConfig = argument == "--show-config";
    const std::string_view mode = showConfig ? (argc > 2 ? argv[2] : defaultMode) : argument;
    RenderSettings settings;
    if (argc > (showConfig ? 3 : 2) || !selectSettings(mode, settings)) {
        printUsage();
        return 1;
    }
    if (settings.width == 0 || settings.height == 0 || settings.spp < 1
        || settings.cameraDepth == 0 || settings.tileSize == 0
        || settings.lightPaths < 0 || settings.lightDepth < 0 || settings.maxGeometry < 0.0
        || settings.groupDistance < 0.0 || settings.groupNormalDot < -1.0 || settings.groupNormalDot > 1.0
        || (settings.compareVisibility && settings.integrator != Integrator::Vpl)) {
        std::cerr << "Invalid render settings. Check the configuration block in src/main.cpp.\n";
        return 1;
    }

    const char* integratorName = settings.integrator == Integrator::Vpl ? "VPL"
        : settings.integrator == Integrator::Nee ? "NEE" : "Pure path tracing";
    std::cout << "ACG " << mode << " | " << integratorName
              << " | " << settings.width << "x" << settings.height << " | " << settings.spp << " SPP"
              << " | sphere: " << (settings.useGlassSphere ? "glass" : "blueGlossy_80")
              << " | camera depth: " << settings.cameraDepth << " | tile: " << settings.tileSize << '\n';
    if (settings.integrator == Integrator::Vpl) {
        std::cout << "VPL paths: " << settings.lightPaths << " | light depth: " << settings.lightDepth
                  << " | G_max: " << settings.maxGeometry << " | visibility: "
                  << (settings.compareVisibility ? "exact + grouped" : settings.groupVisibility ? "grouped" : "exact")
                  << " | group distance: " << settings.groupDistance
                  << " | minimum normal dot: " << settings.groupNormalDot << '\n';
    }
    std::cout << "Save BMP/EXR: " << (settings.saveImages && !settings.compareVisibility ? "yes" : "no") << '\n';
    if (showConfig)
        return 0;

    Film image(settings.width, settings.height);
    Film* film = &image;
    Camera* cam;
    Scene myScene;
    buildSceneCornellBox(cam, film, myScene, settings.useGlassSphere);

    // Lab 2 alternatives are still available in the framework. For a manual
    // lab exercise, use buildSceneSphere or PaintImage above, or construct an
    // IntersectionShader, DepthShader, NormalShader, WhittedShader, DirectShader
    // or AreaShader here and pass it to raytrace.
    const Vector3D bgColor(0.0);
    const Vector3D intersectionColor(0.0);
    const auto start = steady_clock::now();
    if (settings.integrator == Integrator::Nee) {
        NeeShader shader(intersectionColor, bgColor, settings.cameraDepth);
        raytrace(cam, &shader, film, myScene.objectsList, myScene.LightSourceList, settings.spp, settings.tileSize);
    } else if (settings.integrator == Integrator::Ppt) {
        PptShader shader(intersectionColor, bgColor, settings.cameraDepth);
        raytrace(cam, &shader, film, myScene.objectsList, myScene.LightSourceList, settings.spp, settings.tileSize);
    } else {
        VplShader vplShader(bgColor, settings.maxGeometry, settings.cameraDepth,
                            settings.groupDistance, settings.groupNormalDot);
        vplShader.generateVPLs(*myScene.objectsList, *myScene.LightSourceList, settings.lightPaths, settings.lightDepth);
        if (settings.compareVisibility) {
            Film groupedFilm(film->getWidth(), film->getHeight());
            Film* grouped = &groupedFilm;
            // Keep the emitted VPLs and disable direct-light sampling for both passes.
            std::vector<LightSource*> noDirectLights;
            auto* lightList = &noDirectLights;
            auto render = [&](bool grouping, Film*& target) {
                vplShader.setVisibilityGrouping(grouping);
                const auto renderStart = steady_clock::now();
                raytrace(cam, &vplShader, target, myScene.objectsList, lightList, settings.spp, settings.tileSize);
                const double seconds = std::chrono::duration<double>(steady_clock::now() - renderStart).count();
                const size_t rays = vplShader.getVisibilityRayCount();
                std::cout << '\n' << (grouping ? "Grouped" : "Exact") << " VPL shadow rays: "
                          << rays << ", seconds: " << seconds << '\n';
                return rays;
            };
            const size_t exactRays = render(false, film);
            const size_t groupedRays = render(true, grouped);
            double squaredError = 0;
            double squaredReference = 0;
            for (size_t y = 0; y < film->getHeight(); ++y) {
                for (size_t x = 0; x < film->getWidth(); ++x) {
                    const Vector3D reference = film->getPixelValue(x, y);
                    squaredError += (grouped->getPixelValue(x, y) - reference).lengthSq();
                    squaredReference += reference.lengthSq();
                }
            }
            // RMSE is per RGB channel. Relative L2 normalizes by the exact image.
            std::cout << "Saved VPL shadow rays: " << exactRays - groupedRays
                      << "\nLinear RGB RMSE: " << std::sqrt(squaredError / (3.0 * film->getWidth() * film->getHeight()));
            if (squaredReference > 0.0)
                std::cout << "\nRelative L2 error: " << 100.0 * std::sqrt(squaredError / squaredReference) << "%\n";
            else
                std::cout << "\nRelative L2 error: undefined (zero reference)\n";
            return 0;
        }
        vplShader.setVisibilityGrouping(settings.groupVisibility);
        raytrace(cam, &vplShader, film, myScene.objectsList, myScene.LightSourceList, settings.spp, settings.tileSize);
        std::cout << "\nVPL shadow rays: " << vplShader.getVisibilityRayCount() << '\n';
    }
    const auto stop = steady_clock::now();

    if (settings.saveImages) {
        std::cout << "\nSaving output.bmp and output.exr\n";
        film->save();
        film->saveEXR();
    }
    // Includes VPL generation when applicable. File writing is outside the timer.
    std::cout << "\nFINAL_TIME(s): " << std::chrono::duration<double>(stop - start).count() << '\n';
}