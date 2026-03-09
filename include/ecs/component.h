#pragma once

#include <cstdint>

namespace mmo {

using ComponentTypeId = uint32_t;

inline ComponentTypeId GetNextComponentTypeId() {
    static ComponentTypeId nextId = 0;
    return nextId++;
}

template <typename T>
ComponentTypeId GetComponentTypeId() {
    static ComponentTypeId id = GetNextComponentTypeId();
    return id;
}

class IComponent {
public:
    virtual ~IComponent() = default;
    virtual ComponentTypeId GetTypeId() const = 0;
};

template <typename T>
class Component : public IComponent {
public:
    static ComponentTypeId GetStaticTypeId() {
        return GetComponentTypeId<T>();
    }
    
    ComponentTypeId GetTypeId() const override {
        return GetStaticTypeId();
    }
};

} // namespace mmo
