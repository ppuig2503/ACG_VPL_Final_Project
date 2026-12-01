//UPF - ACG - 2026_27
#include <iostream>
#include <algorithm>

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

typedef std::chrono::duration<double, std::milli> durationMs;


void buildSceneCornellBox(Camera*& cam, Film*& film,
    Scene myScene)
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
	Shape* s2 = new Sphere(radius, sphereTransform2, transmissive); // transmissive for it to be a glass sphere, blueglossy_80 for it to be a glossy sphere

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
              std::vector<Shape*>* &objectsList, std::vector<LightSource*>* &lightSourceList, int spp = 256)
{
    
    double my_PI = 0.0;
    double n_estimations = 0.0;
    unsigned int sizeBar = 40;

    size_t resX = film->getWidth();
    size_t resY = film->getHeight();

    // Main raytracing loop
    // Out-most loop invariant: we have rendered lin lines

    const auto* vplShader = dynamic_cast<const VplShader*>(shader);
    constexpr size_t tileSize = 4;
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

int main(int argc, char* argv[])
{
    const std::string mode = argc > 1 ? argv[1] : "";
    const bool compareVisibility = mode == "--compare-visibility";
    std::string separator     = "\n----------------------------------------------\n";
    std::string separatorStar = "\n**********************************************\n";
    std::cout << separator << "RT-ACG - Ray Tracer for \"Advanced Computer Graphics\"" << separator << std::endl;

    // Create an empty film
    Film *film;
    film = compareVisibility ? new Film(180, 128) : new Film(720, 512);


    // Declare the shader
    Vector3D bgColor(0.0, 0.0, 0.0); // Background color (for rays which do not intersect anything)
    Vector3D intersectionColor(0,0,0);
    
    //First Assignment
    //Shader *shader = new IntersectionShader (intersectionColor, bgColor); //TASK 4.2 shader
    //Shader *depthshader = new DepthShader (intersectionColor,7.5f, bgColor); //TASK 4.3 shader
    //Shader* normalshader = new NormalShader(intersectionColor, bgColor); // TASK 4.4 shader
    //Shader* whittedshader = new WhittedShader(intersectionColor, bgColor);
    //Shader* directshader = new DirectShader(intersectionColor, bgColor);
	//Shader* areashader = new AreaShader(intersectionColor, bgColor);
    //Shader* pptshader = new PptShader(intersectionColor, bgColor);
    //Shader* neeshader = new NeeShader(intersectionColor, bgColor);
    //(... normal, whitted) ...

  

    // Build the scene---------------------------------------------------------
    // 
    // Declare pointers to all the variables which describe the scene
    Camera* cam;
    Scene myScene;
    //Create Scene Geometry and Illumiantion
    //buildSceneSphere(cam, film, myScene); //Task 2,3,4;
    buildSceneCornellBox(cam, film, myScene); //Task 5

    //---------------------------------------------------------------------------

    //Paint Image ONLY TASK 1
    //PaintImage(film);

    // Launch some rays! TASK 2,3,...   
    auto start = high_resolution_clock::now();
    //raytrace(cam, shader, film, myScene.objectsList, myScene.LightSourceList);// TASK 4.2
    //raytrace(cam, depthshader, film, myScene.objectsList, myScene.LightSourceList); //TASK 4.3
    //raytrace(cam, normalshader, film, myScene.objectsList, myScene.LightSourceList); //TASK 4.4
    //raytrace(cam, whittedshader, film, myScene.objectsList, myScene.LightSourceList);
    //raytrace(cam, directshader, film, myScene.objectsList, myScene.LightSourceList);
	//raytrace(cam, areashader, film, myScene.objectsList, myScene.LightSourceList);
    constexpr int numLightPaths = 250;
    constexpr int maxLightDepth = 4;
    constexpr double maxGeometry = 0.1; // Upper bound on the VPL geometry term (scene units^-2).
    constexpr int spp = 32; // Independent area-light samples per pixel.
    VplShader vplShader(bgColor, maxGeometry);
    vplShader.generateVPLs(*myScene.objectsList, *myScene.LightSourceList,
                           compareVisibility ? 1024 : numLightPaths, maxLightDepth);
    if (compareVisibility) {
        Film groupedFilm(film->getWidth(), film->getHeight());
        Film* grouped = &groupedFilm;
        std::vector<LightSource*> noDirectLights;
        auto* lightList = &noDirectLights;

        auto render = [&](bool grouping, Film*& target) {
            vplShader.setVisibilityGrouping(grouping);
            const auto renderStart = steady_clock::now();
            raytrace(cam, &vplShader, target, myScene.objectsList, lightList, 1);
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
        std::cout << "Saved VPL shadow rays: " << exactRays - groupedRays
                  << "\nLinear RGB RMSE: " << std::sqrt(squaredError / (3.0 * film->getWidth() * film->getHeight()))
                  << "\nRelative L2 error: " << 100.0 * std::sqrt(squaredError / squaredReference) << "%\n";
        delete film;
        return 0;
    }
    vplShader.setVisibilityGrouping(mode != "--exact-visibility");
    raytrace(cam, &vplShader, film, myScene.objectsList, myScene.LightSourceList, spp);
    //raytrace(cam, pptshader, film, myScene.objectsList, myScene.LightSourceList);
    //raytrace(cam, neeshader, film, myScene.objectsList, myScene.LightSourceList);
    auto stop = high_resolution_clock::now();

    

    // Save the final result to file
    std::cout << "\n\nSaving the result to file output.bmp\n" << std::endl;
    film->save();
    film->saveEXR();

    float durationS = (durationMs(stop - start) / 1000.0).count() ;
    std::cout <<  "FINAL_TIME(s): " << durationS << std::endl;


    std::cout << "\n\n" << std::endl;
    return 0;
}

