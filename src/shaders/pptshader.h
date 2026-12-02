#ifndef PPTSHADER_H
#define PPTSHADER_H

#include "shader.h"


class PptShader : public Shader
{
public:
    PptShader();
    PptShader(Vector3D hitColor, Vector3D bgColor_, size_t cameraDepthLimit = 4);

    virtual Vector3D computeColor(const Ray& r,
        const std::vector<Shape*>& objList,
        const std::vector<LightSource*>& lsList) const;

    Vector3D hitColor;

private:
    size_t cameraDepthLimit = 4;
};

#endif // AREASHADER_H
