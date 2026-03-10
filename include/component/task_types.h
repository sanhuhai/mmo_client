#pragma once

#include <string>
#include <vector>
#include <cstdint>
#include <ctime>

namespace mmo {

enum class TaskType {
    Daily = 0,      // 每日任务
    Weekly = 1,     // 每周任务
    Monthly = 2,    // 每月任务
    Seasonal = 3,   // 赛季任务
    Main = 4,       // 主线任务
    Side = 5        // 支线任务
};

enum class TaskStatus {
    Unaccepted = 0, // 未接取
    Accepted = 1,   // 已接取
    InProgress = 2, // 进行中
    Completed = 3,  // 已完成
    Claimed = 4     // 已领取奖励
};

struct TaskProgress {
    uint64_t taskId = 0;
    TaskStatus status = TaskStatus::Unaccepted;
    int32_t progress = 0;
    int32_t target = 0;
    std::time_t acceptTime = 0;
    std::time_t completeTime = 0;
    
    TaskProgress() {
        acceptTime = std::time(nullptr);
    }
    
    TaskProgress(uint64_t id, int32_t tar) 
        : taskId(id), target(tar) {
        acceptTime = std::time(nullptr);
    }
    
    bool IsCompleted() const {
        return progress >= target && status == TaskStatus::InProgress;
    }
    
    bool CanClaim() const {
        return status == TaskStatus::Completed;
    }
};

struct TaskReward {
    int32_t gold = 0;
    int32_t silver = 0;
    int32_t copper = 0;
    int32_t exp = 0;
    int32_t itemId = 0;
    int32_t itemCount = 0;
    
    TaskReward() = default;
    
    TaskReward(int32_t g, int32_t e) 
        : gold(g), exp(e) {}
};

struct TaskInfo {
    uint64_t taskId = 0;
    std::string name;
    std::string description;
    TaskType type = TaskType::Daily;
    int32_t levelReq = 1;
    int32_t target = 0;
    std::string targetType;
    TaskReward reward;
    std::vector<uint64_t> prerequisites;
    bool repeatable = false;
    int32_t maxCount = 1;
    int32_t currentCount = 0;
    
    TaskInfo() = default;
    
    bool IsAvailable(int32_t playerLevel) const {
        return playerLevel >= levelReq;
    }
    
    bool HasPrerequisites() const {
        return !prerequisites.empty();
    }
};

} // namespace mmo