#pragma once

#include "ecs/system.h"
#include "ecs/world.h"
#include "component/task_types.h"
#include "component/task_component.h"
#include "component/player_component.h"
#include "core/logger.h"
#include <random>
#include <fstream>
#include <string>
#include <vector>


namespace mmo {



class TaskSystem : public System<mmo::TaskComponent, mmo::PlayerComponent> {
public:
    TaskSystem() : randomEngine_(randomDevice_()) {}
    
    void Initialize() override {
        LOG_INFO("TaskSystem initialized");
        LoadTasksFromDatabase();
    }
    
    void Update(float deltaTime) override {
        if (!world_) return;
        
        auto entities = world_->GetEntitiesWithComponents<mmo::TaskComponent, mmo::PlayerComponent>();
        
        for (auto& entity : entities) {
            auto* taskComp = world_->GetComponent<mmo::TaskComponent>(entity);
            auto* playerComp = world_->GetComponent<mmo::PlayerComponent>(entity);
            
            if (!taskComp || !playerComp) continue;
            
            // Check for task refreshes
            CheckTaskRefreshes(taskComp);
        }
    }
    
    void Shutdown() override {
        LOG_INFO("TaskSystem shutdown");
    }
    
    // Load tasks from database
    void LoadTasksFromDatabase() {
        // For testing, we'll create some dummy tasks
        CreateDummyTasks();
    }
    
    // Create dummy tasks for testing
    void CreateDummyTasks() {
        // Daily tasks
        ::mmo::TaskInfo dailyTask1;
        dailyTask1.taskId = 1001;
        dailyTask1.name = "消灭怪物";
        dailyTask1.description = "消灭10个怪物";
        dailyTask1.type = ::mmo::TaskType::Daily;
        dailyTask1.levelReq = 1;
        dailyTask1.target = 10;
        dailyTask1.targetType = "kill_monster";
        dailyTask1.reward.gold = 100;
        dailyTask1.reward.exp = 500;
        dailyTask1.repeatable = true;
        dailyTask1.maxCount = 3;
        taskInfos_.push_back(dailyTask1);
        
        // Main tasks
        ::mmo::TaskInfo mainTask1;
        mainTask1.taskId = 5001;
        mainTask1.name = "初入江湖";
        mainTask1.description = "与新手指导NPC对话";
        mainTask1.type = ::mmo::TaskType::Main;
        mainTask1.levelReq = 1;
        mainTask1.target = 1;
        mainTask1.targetType = "talk_to_npc";
        mainTask1.reward.gold = 1000;
        mainTask1.reward.exp = 1000;
        mainTask1.repeatable = false;
        mainTask1.maxCount = 1;
        taskInfos_.push_back(mainTask1);
        
        LOG_INFO("Loaded {} dummy tasks", taskInfos_.size());
    }
    
    // Get available tasks for player
    std::vector<::mmo::TaskInfo> GetAvailableTasks(mmo::Entity playerEntity) {
        if (!world_) return {};
        
        auto* playerComp = world_->GetComponent<mmo::PlayerComponent>(playerEntity);
        auto* taskComp = world_->GetComponent<mmo::TaskComponent>(playerEntity);
        
        if (!playerComp || !taskComp) return {};
        
        std::vector<::mmo::TaskInfo> availableTasks;
        
        for (const auto& taskInfo : taskInfos_) {
            // Check level requirement
            if (!taskInfo.IsAvailable(playerComp->level)) {
                continue;
            }
            
            // Check if task is already accepted
            if (taskComp->GetTaskProgress(taskInfo.taskId)) {
                continue;
            }
            
            // Check prerequisites
            if (taskInfo.HasPrerequisites()) {
                bool prerequisitesMet = true;
                for (const auto& prereqId : taskInfo.prerequisites) {
                    ::mmo::TaskProgress* prereqProgress = taskComp->GetTaskProgress(prereqId);
                    if (!prereqProgress || prereqProgress->status != ::mmo::TaskStatus::Claimed) {
                        prerequisitesMet = false;
                        break;
                    }
                }
                if (!prerequisitesMet) {
                    continue;
                }
            }
            
            availableTasks.push_back(taskInfo);
        }
        
        return availableTasks;
    }
    
    // Accept task
    bool AcceptTask(mmo::Entity playerEntity, uint64_t taskId) {
        if (!world_) return false;
        
        auto* taskComp = world_->GetComponent<mmo::TaskComponent>(playerEntity);
        if (!taskComp) return false;
        
        // Check if task exists
        ::mmo::TaskInfo* taskInfo = nullptr;
        for (const auto& info : taskInfos_) {
            if (info.taskId == taskId) {
                taskInfo = const_cast<::mmo::TaskInfo*>(&info);
                break;
            }
        }
        
        if (!taskInfo) return false;
        
        // Add task info to component if not already present
        if (!taskComp->GetTaskInfo(taskId)) {
            taskComp->taskInfos.push_back(*taskInfo);
        }
        
        // Accept the task
        return taskComp->AcceptTask(taskId);
    }
    
    // Update task progress
    bool UpdateTaskProgress(mmo::Entity playerEntity, const std::string& targetType, int32_t amount) {
        if (!world_) return false;
        
        auto* taskComp = world_->GetComponent<mmo::TaskComponent>(playerEntity);
        if (!taskComp) return false;
        
        bool updated = false;
        
        for (auto& task : taskComp->tasks) {
            if (task.status != ::mmo::TaskStatus::InProgress) {
                continue;
            }
            
            ::mmo::TaskInfo* info = taskComp->GetTaskInfo(task.taskId);
            if (info && info->targetType == targetType) {
                updated = taskComp->UpdateProgress(task.taskId, amount) || updated;
            }
        }
        
        return updated;
    }
    
    // Claim task reward
    bool ClaimTaskReward(mmo::Entity playerEntity, uint64_t taskId) {
        if (!world_) return false;
        
        auto* taskComp = world_->GetComponent<mmo::TaskComponent>(playerEntity);
        auto* playerComp = world_->GetComponent<mmo::PlayerComponent>(playerEntity);
        
        if (!taskComp || !playerComp) return false;
        
        // Check if task can be claimed
        ::mmo::TaskProgress* progress = taskComp->GetTaskProgress(taskId);
        if (!progress || !progress->CanClaim()) {
            return false;
        }
        
        // Get task info
        ::mmo::TaskInfo* taskInfo = taskComp->GetTaskInfo(taskId);
        if (!taskInfo) return false;
        
        // Give reward to player
        playerComp->exp += taskInfo->reward.exp;
        // Add gold, items, etc.
        
        LOG_INFO("Player {} claimed reward for task {}: {} exp, {} gold", 
                 playerComp->name, taskInfo->name, taskInfo->reward.exp, taskInfo->reward.gold);
        
        // Mark task as claimed
        return taskComp->ClaimReward(taskId);
    }
    
    // Get player's tasks
    std::vector<::mmo::TaskProgress> GetPlayerTasks(mmo::Entity playerEntity) {
        if (!world_) return {};
        
        auto* taskComp = world_->GetComponent<mmo::TaskComponent>(playerEntity);
        if (!taskComp) return {};
        
        return taskComp->tasks;
    }
    
    // Get player's tasks by status
    std::vector<::mmo::TaskProgress> GetPlayerTasksByStatus(mmo::Entity playerEntity, ::mmo::TaskStatus status) {
        if (!world_) return {};
        
        auto* taskComp = world_->GetComponent<mmo::TaskComponent>(playerEntity);
        if (!taskComp) return {};
        
        return taskComp->GetTasksByStatus(status);
    }
    
    // Get player's tasks by type
    std::vector<::mmo::TaskProgress> GetPlayerTasksByType(mmo::Entity playerEntity, ::mmo::TaskType type) {
        if (!world_) return {};
        
        auto* taskComp = world_->GetComponent<mmo::TaskComponent>(playerEntity);
        if (!taskComp) return {};
        
        return taskComp->GetTasksByType(type);
    }
    
    // Refresh tasks
    void RefreshTasks(mmo::Entity playerEntity) {
        if (!world_) return;
        
        auto* taskComp = world_->GetComponent<mmo::TaskComponent>(playerEntity);
        if (!taskComp) return;
        
        // Clear completed tasks
        int32_t cleared = taskComp->ClearCompletedTasks();
        if (cleared > 0) {
            LOG_INFO("Cleared {} completed tasks", cleared);
        }
        
        // Refresh daily tasks
        taskComp->RefreshDailyTasks();
        
        // Refresh weekly tasks
        taskComp->RefreshWeeklyTasks();
        
        // Refresh monthly tasks
        taskComp->RefreshMonthlyTasks();
    }
    
private:
    // Check for task refreshes
    void CheckTaskRefreshes(mmo::TaskComponent* taskComp) {
        // Implement task refresh logic based on time
    }
    
    std::vector<::mmo::TaskInfo> taskInfos_;
    std::random_device randomDevice_;
    std::mt19937 randomEngine_;
};

} // namespace mmo
