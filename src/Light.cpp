#include "Light.h"
#include "ShaderProgram.h"

void Light::attach(ShaderProgram* sp) {
    if (!sp) return;
    Observable::attach(sp);
    sp->attachLight(this); // keep shader's light list in sync
}

void Light::detach(ShaderProgram* sp) {
    if (!sp) return;
    Observable::detach(sp);
    sp->detachLight(this);
}
