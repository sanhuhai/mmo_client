#include "ecs/world.h"

namespace mmo {

Entity World::CreateEntity() {
    EntityId id;
    if (!freeEntityIds_.empty()) {
        id = freeEntityIds_.back();
        freeEntityIds_.pop_back();
    } else {
        id = nextEntityId_++;
    }
    
    entityComponentMasks_[id] = ComponentMask();
    return Entity(id);
}

void World::DestroyEntity(Entity entity) {
    if (!IsEntityValid(entity)) return;
    
    EntityId id = entity.GetId();
    components_.erase(id);
    entityComponentMasks_.erase(id);
    freeEntityIds_.push_back(id);
}

bool World::IsEntityValid(Entity entity) const {
    return entity.IsValid() && entityComponentMasks_.find(entity.GetId()) != entityComponentMasks_.end();
}

void World::Update(float deltaTime) {
    for (auto& system : systems_) {
        system->Update(deltaTime);
    }
}

void World::Initialize() {
    for (auto& system : systems_) {
        system->Initialize();
    }
}

void World::Shutdown() {
    for (auto& system : systems_) {
        system->Shutdown();
    }
    
    components_.clear();
    entityComponentMasks_.clear();
    freeEntityIds_.clear();
}

} // namespace mmo
