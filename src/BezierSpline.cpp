#include "BezierSpline.h"

#include <glm/glm.hpp>
#include <algorithm>
#include <cmath>

namespace {
float clamp01(float t) { return std::clamp(t, 0.0f, 1.0f); }
}

glm::vec3 BezierSpline::evalSegment(size_t segIdx, float t) const {
    const size_t base = segIdx * 3;
    if (points_.size() < base + 4) return glm::vec3(0.0f);
    glm::vec3 P0 = points_[base + 0];
    glm::vec3 P1 = points_[base + 1];
    glm::vec3 P2 = points_[base + 2];
    glm::vec3 P3 = points_[base + 3];

    float u = 1.0f - t;
    float u2 = u * u;
    float t2 = t * t;
    return u2 * u * P0
         + 3.0f * u2 * t * P1
         + 3.0f * u * t2 * P2
         + t2 * t * P3;
}


glm::vec3 BezierSpline::evaluate(float t) const {
    if (!valid()) return glm::vec3(0.0f);
    float clamped = clamp01(t);
    size_t segs = segmentCount();
    float scaled = clamped * static_cast<float>(segs);
    size_t segIdx = static_cast<size_t>(std::floor(scaled));
    if (segIdx >= segs) segIdx = segs - 1;
    float localT = scaled - static_cast<float>(segIdx);
    return evalSegment(segIdx, localT);
}



void BezierSplineTransform::setControlPoints(const std::vector<glm::vec3>& pts) {
    spline_.setControlPoints(pts);
    setT(t_);
}

void BezierSplineTransform::setT(float t) {
    t_ = clamp01(t);
}

glm::vec3 BezierSplineTransform::position() const {
    if (spline_.valid()) return spline_.evaluate(t_);
    const auto& pts = spline_.controlPoints();
    if (!pts.empty()) return pts.front();
    return glm::vec3(0.0f);
}

void BezierSplineTransform::advance(float dt) {
    if (!spline_.valid()) return;
    float step = speed_ * dt;
    t_ += step;
    if (loop_) {
        t_ = std::fmod(t_, 1.0f);
        if (t_ < 0.0f) t_ += 1.0f;
    } else {
        t_ = clamp01(t_);
    }
}

glm::mat4 BezierSplineTransform::matrix() const {
    glm::mat4 M(1.0f);
    glm::vec3 pos = position();
    M[3] = glm::vec4(pos, 1.0f); 
    return M;
}
