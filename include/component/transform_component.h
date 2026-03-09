#pragma once

#include "ecs/component.h"
#include "common.pb.h"
#include <cmath>

namespace mmo {

class TransformComponent : public Component<TransformComponent> {
public:
    ::mmo::Vector3 position;
    ::mmo::Vector3 rotation;
    ::mmo::Vector3 scale;
    
    TransformComponent() {
        scale.set_x(1.0f);
        scale.set_y(1.0f);
        scale.set_z(1.0f);
    }
    TransformComponent(const ::mmo::Vector3& pos, const ::mmo::Vector3& rot = {}, const ::mmo::Vector3& scl = {}) {
        position = pos;
        rotation = rot;
        scale = scl;
        if (scale.x() == 0 && scale.y() == 0 && scale.z() == 0) {
            scale.set_x(1.0f);
            scale.set_y(1.0f);
            scale.set_z(1.0f);
        }
    }
};

inline float Vector3Length(const ::mmo::Vector3& v) {
    return std::sqrt(v.x() * v.x() + v.y() * v.y() + v.z() * v.z());
}

inline ::mmo::Vector3 Vector3Subtract(const ::mmo::Vector3& a, const ::mmo::Vector3& b) {
    ::mmo::Vector3 result;
    result.set_x(a.x() - b.x());
    result.set_y(a.y() - b.y());
    result.set_z(a.z() - b.z());
    return result;
}

} // namespace mmo
