#pragma once

struct Material {
    float ra = 1.0f;
    float rd = 1.0f;
    float rs = 1.0f;
    float h  = 32.0f;

    Material() = default;
    Material(float ra_, float rd_, float rs_, float h_) : ra(ra_), rd(rd_), rs(rs_), h(h_) {}
};

