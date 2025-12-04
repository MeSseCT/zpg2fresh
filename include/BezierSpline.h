#pragma once

#include "Transform.h"
#include <glm/glm.hpp>
#include <vector>

class BezierSpline {
public:
    BezierSpline() = default;

    void setControlPoints(const std::vector<glm::vec3>& pts) { points_ = pts; }
    const std::vector<glm::vec3>& controlPoints() const { return points_; }

    // nummber of cubic segments - needs 4 + 3*(n-1) control points
    size_t segmentCount() const { return (points_.size() >= 4) ? (points_.size() - 1) / 3 : 0; }
    bool valid() const { return segmentCount() > 0; }

    glm::vec3 evaluate(float t) const;

private:
    glm::vec3 evalSegment(size_t segIdx, float t) const;

    std::vector<glm::vec3> points_;
};


class BezierSplineTransform : public Transform {
public:
    BezierSplineTransform() = default;
    explicit BezierSplineTransform(const std::vector<glm::vec3>& pts) { setControlPoints(pts); }

    void setControlPoints(const std::vector<glm::vec3>& pts);
    void setSpeed(float s) { speed_ = s; }
    void setLoop(bool l) { loop_ = l; }

    void setT(float t);
    float t() const { return t_; }

    glm::vec3 position() const;

    // speed * dt --normalized domain [0,1]
    void advance(float dt);

    glm::mat4 matrix() const override;

private:
    BezierSpline spline_;
    float t_ = 0.0f;       
    float speed_ = 0.12f; 
    bool loop_ = true;
};
