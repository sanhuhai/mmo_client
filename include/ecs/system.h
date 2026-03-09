#pragma once

#include "entity.h"
#include "component.h"
#include <vector>
#include <unordered_map>
#include <memory>
#include <functional>

namespace mmo {

class World;

class ISystem {
public:
    virtual ~ISystem() = default;
    virtual void Initialize() {}
    virtual void Update(float deltaTime) = 0;
    virtual void Shutdown() {}
    
    void SetWorld(World* world) { world_ = world; }
    World* GetWorld() const { return world_; }
    
protected:
    World* world_ = nullptr;
};

template <typename... Components>
class System : public ISystem {
public:
    System() {
        ComponentMask mask;
        (mask.set(GetComponentTypeId<Components>()), ...);
        componentMask_ = mask;
    }
    
    const ComponentMask& GetComponentMask() const { return componentMask_; }
    
protected:
    ComponentMask componentMask_;
};

} // namespace mmo
