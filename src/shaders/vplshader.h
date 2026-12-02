#ifndef VPLSHADER_H
#define VPLSHADER_H

#include "shader.h"

struct VPL
{
    Vector3D pos;
    Vector3D normal;
    Vector3D flux; // Incident path flux times the diffuse BRDF at this vertex.
};

class VplShader : public Shader
{
public:
    explicit VplShader(Vector3D bgColor = Vector3D(0.0), double maxGeometry = 1.0,
                       size_t cameraDepthLimit = 4, double groupDistance = 0.15,
                       double groupNormalDot = 0.99);

    void generateVPLs(const std::vector<Shape*>& objList,
                      const std::vector<LightSource*>& lsList, int numPaths, int maxDepth);
    Vector3D computeColor(const Ray& r, const std::vector<Shape*>& objList,
                          const std::vector<LightSource*>& lsList) const override;
    void setVisibilityGrouping(bool enabled);
    void beginVisibilityTile() const;
    size_t getVisibilityRayCount() const { return visibilityRayCount; }

private:
    struct VisibilityGroup
    {
        Intersection representative;
        std::vector<signed char> visibility; // -1 unknown, 0 blocked, 1 visible
    };

    VisibilityGroup& findVisibilityGroup(const Intersection& hit) const;
    double maxGeometry;
    size_t cameraDepthLimit;
    double groupDistance;
    double groupNormalDot;
    std::vector<VPL> vplList;
    bool groupVisibility = false;
    mutable std::vector<VisibilityGroup> visibilityGroups;
    mutable size_t visibilityRayCount = 0;
};

#endif // VPLSHADER_H
