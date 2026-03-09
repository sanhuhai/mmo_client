#pragma once

#include "entity.h"
#include "component.h"
#include "system.h"
#include <vector>
#include <unordered_map>
#include <memory>
#include <typeindex>
#include <any>

namespace mmo {

class World {
public:
    World() = default;
    ~World() = default;
    
    // Entity management
    Entity CreateEntity();
    void DestroyEntity(Entity entity);
    bool IsEntityValid(Entity entity) const;
    
    // Component management
    template <typename T, typename... Args>
    T* AddComponent(Entity entity, Args&&... args);
    
    template <typename T>
    void RemoveComponent(Entity entity);
    
    template <typename T>
    T* GetComponent(Entity entity);
    
    template <typename T>
    bool HasComponent(Entity entity) const;
    
    template <typename... Components>
    std::vector<Entity> GetEntitiesWithComponents();
    
    // System management
    template <typename T, typename... Args>
    T* AddSystem(Args&&... args);
    
    template <typename T>
    void RemoveSystem();
    
    template <typename T>
    T* GetSystem();
    
    // Update
    void Update(float deltaTime);
    void Initialize();
    void Shutdown();
    
private:
    EntityId nextEntityId_ = 1;
    std::vector<EntityId> freeEntityIds_;
    
    // Component storage: entity -> component type -> component data
    std::unordered_map<EntityId, std::unordered_map<ComponentTypeId, std::any>> components_;
    
    // Component masks for each entity
    std::unordered_map<EntityId, ComponentMask> entityComponentMasks_;
    
    // Systems
    std::vector<std::unique_ptr<ISystem>> systems_;
    std::unordered_map<std::type_index, ISystem*> systemMap_;
};

// Template implementations

template <typename T, typename... Args>
T* World::AddComponent(Entity entity, Args&&... args) {
    if (!IsEntityValid(entity)) return nullptr;
    
    auto component = std::make_any<T>(std::forward<Args>(args)...);
    ComponentTypeId typeId = T::GetStaticTypeId();
    
    components_[entity.GetId()][typeId] = std::move(component);
    entityComponentMasks_[entity.GetId()].set(typeId);
    
    return std::any_cast<T>(&components_[entity.GetId()][typeId]);
}

template <typename T>
void World::RemoveComponent(Entity entity) {
    if (!IsEntityValid(entity)) return;
    
    ComponentTypeId typeId = T::GetStaticTypeId();
    auto it = components_.find(entity.GetId());
    if (it != components_.end()) {
        it->second.erase(typeId);
        entityComponentMasks_[entity.GetId()].reset(typeId);
    }
}

template <typename T>
T* World::GetComponent(Entity entity) {
    if (!IsEntityValid(entity)) return nullptr;
    
    ComponentTypeId typeId = T::GetStaticTypeId();
    auto it = components_.find(entity.GetId());
    if (it != components_.end()) {
        auto compIt = it->second.find(typeId);
        if (compIt != it->second.end()) {
            return std::any_cast<T>(&compIt->second);
        }
    }
    return nullptr;
}

template <typename T>
bool World::HasComponent(Entity entity) const {
    if (!IsEntityValid(entity)) return false;
    
    auto maskIt = entityComponentMasks_.find(entity.GetId());
    if (maskIt == entityComponentMasks_.end()) return false;
    
    return maskIt->second.test(T::GetStaticTypeId());
}

template <typename... Components>
std::vector<Entity> World::GetEntitiesWithComponents() {
    std::vector<Entity> result;
    ComponentMask requiredMask;
    (requiredMask.set(GetComponentTypeId<Components>()), ...);
    
    for (const auto& [entityId, mask] : entityComponentMasks_) {
        if ((mask & requiredMask) == requiredMask) {
            result.emplace_back(entityId);
        }
    }
    return result;
}

template <typename T, typename... Args>
T* World::AddSystem(Args&&... args) {
    auto system = std::make_unique<T>(std::forward<Args>(args)...);
    system->SetWorld(this);
    T* rawPtr = system.get();
    
    systems_.push_back(std::move(system));
    systemMap_[std::type_index(typeid(T))] = rawPtr;
    
    return rawPtr;
}

template <typename T>
void World::RemoveSystem() {
    auto it = systemMap_.find(std::type_index(typeid(T)));
    if (it != systemMap_.end()) {
        systems_.erase(std::remove_if(systems_.begin(), systems_.end(),
            [it](const std::unique_ptr<ISystem>& sys) {
                return sys.get() == it->second;
            }), systems_.end());
        systemMap_.erase(it);
    }
}

template <typename T>
T* World::GetSystem() {
    auto it = systemMap_.find(std::type_index(typeid(T)));
    if (it != systemMap_.end()) {
        return static_cast<T*>(it->second);
    }
    return nullptr;
}

} // namespace mmo
