#pragma once

#include "ecs/component.h"
#include "component/task_types.h"

namespace mmo {

class TaskComponent : public Component<TaskComponent> {
public:
    std::vector<TaskProgress> tasks;
    std::vector<TaskInfo> taskInfos;
    int32_t activeTasks = 0;
    int32_t maxActiveTasks = 10;
    
    TaskComponent() = default;
    
    // Add task progress
    bool AddTaskProgress(const TaskProgress& progress) {
        if (activeTasks >= maxActiveTasks) {
            return false;
        }
        
        tasks.push_back(progress);
        activeTasks++;
        return true;
    }
    
    // Get task progress by ID
    TaskProgress* GetTaskProgress(uint64_t taskId) {
        for (auto& task : tasks) {
            if (task.taskId == taskId) {
                return &task;
            }
        }
        return nullptr;
    }
    
    // Get task info by ID
    TaskInfo* GetTaskInfo(uint64_t taskId) {
        for (auto& info : taskInfos) {
            if (info.taskId == taskId) {
                return &info;
            }
        }
        return nullptr;
    }
    
    // Get task info by ID (const version)
    const TaskInfo* GetTaskInfo(uint64_t taskId) const {
        for (const auto& info : taskInfos) {
            if (info.taskId == taskId) {
                return &info;
            }
        }
        return nullptr;
    }
    
    // Update task progress
    bool UpdateProgress(uint64_t taskId, int32_t amount) {
        TaskProgress* progress = GetTaskProgress(taskId);
        if (!progress || progress->status != TaskStatus::InProgress) {
            return false;
        }
        
        progress->progress += amount;
        if (progress->IsCompleted()) {
            progress->status = TaskStatus::Completed;
            progress->completeTime = std::time(nullptr);
        }
        
        return true;
    }
    
    // Accept task
    bool AcceptTask(uint64_t taskId) {
        TaskProgress* progress = GetTaskProgress(taskId);
        if (progress) {
            if (progress->status == TaskStatus::Unaccepted) {
                progress->status = TaskStatus::InProgress;
                return true;
            }
            return false;
        }
        
        // Create new task progress
        TaskInfo* info = GetTaskInfo(taskId);
        if (!info) {
            return false;
        }
        
        TaskProgress newProgress(taskId, info->target);
        newProgress.status = TaskStatus::InProgress;
        return AddTaskProgress(newProgress);
    }
    
    // Claim reward
    bool ClaimReward(uint64_t taskId) {
        TaskProgress* progress = GetTaskProgress(taskId);
        if (!progress || !progress->CanClaim()) {
            return false;
        }
        
        progress->status = TaskStatus::Claimed;
        return true;
    }
    
    // Get tasks by status
    std::vector<TaskProgress> GetTasksByStatus(TaskStatus status) const {
        std::vector<TaskProgress> result;
        for (const auto& task : tasks) {
            if (task.status == status) {
                result.push_back(task);
            }
        }
        return result;
    }
    
    // Get tasks by type
    std::vector<TaskProgress> GetTasksByType(TaskType type) const {
        std::vector<TaskProgress> result;
        for (const auto& task : tasks) {
            const TaskInfo* info = GetTaskInfo(task.taskId);
            if (info && info->type == type) {
                result.push_back(task);
            }
        }
        return result;
    }
    
    // Clear completed tasks
    int32_t ClearCompletedTasks() {
        int32_t count = 0;
        std::vector<TaskProgress> newTasks;
        newTasks.reserve(tasks.size());
        
        for (size_t i = 0; i < tasks.size(); i++) {
            if (tasks[i].status != TaskStatus::Claimed) {
                newTasks.push_back(tasks[i]);
            } else {
                count++;
                activeTasks--;
            }
        }
        
        tasks.swap(newTasks);
        return count;
    }
    
    // Refresh daily tasks
    void RefreshDailyTasks() {
        // Implement daily task refresh logic
    }
    
    // Refresh weekly tasks
    void RefreshWeeklyTasks() {
        // Implement weekly task refresh logic
    }
    
    // Refresh monthly tasks
    void RefreshMonthlyTasks() {
        // Implement monthly task refresh logic
    }
};

} // namespace mmo
