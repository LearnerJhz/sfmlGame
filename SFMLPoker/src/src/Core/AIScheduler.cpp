#include "AIScheduler.h"

bool AIScheduler::isDone()const {
    return simulatedTime >= maxDuration || simulatedCount >= totalSimulations;
}

void AIScheduler::tick(double deltaTime) {
    if (!isRunning_) return;
    simulatedTime += deltaTime;
}

void AIScheduler::log() {
    LOG_INFO("  - 当前模拟次数: %zu", simulatedCount);
    LOG_INFO("  - 当前胜利次数: %zu", winCount);
    LOG_INFO("  - 当前胜率: %.2f%%", winProbability * 100.0f);
    LOG_INFO("  - 执行帧数(runCount): %d", runCount);
}

float AIScheduler::getWinProb() {
    if (simulatedCount == 0)return 0.f;
    winProbability = winCount * 1.0 / simulatedCount;
    return winProbability;
}
size_t AIScheduler::advisedSimulations() {
    float lastFrameElapsedTime = 0.1;
    ++runCount;
    // 计算剩余资源
    const double remainingTime = maxDuration - simulatedTime;
    const size_t remainingSim = totalSimulations - simulatedCount;

    //double budgetPerFrame = 1.0 / frameRate * 0.5; // 最多允许占用 50% 帧时间
    //double simulationCost = averageTimePerSimulation(); // 可以估算或移动平均
    //size_t maxByBudget = static_cast<size_t>(budgetPerFrame / simulationCost);

    // 预估剩余可用帧数（基于当前帧率）
    size_t estimatedFrames = static_cast<size_t>(remainingTime * frameRate);
    estimatedFrames = std::max<size_t>(1, estimatedFrames);  // 保证至少有1帧

    /* 动态调度策略：
     *  权重机制：随时间推移降低模拟强度（权重从1.0线性降到0.1）
     *  分配逻辑：根据剩余模拟次数和剩余帧数动态分配
     */
    const double weight = std::min(
        std::max(1.0 - (simulatedTime / maxDuration), 0.1),
        1.0
    );
    size_t targetThisFrame = static_cast<size_t>((remainingSim * weight) / estimatedFrames);

    // 应用每帧模拟次数限制
    const size_t clamped = std::min(
        std::max(targetThisFrame, static_cast<size_t>(minPerFrame)),
        static_cast<size_t>(maxPerFrame)
    );

    simulatedCount += clamped;
    return clamped;
}
void AIScheduler::restart() {
    simulatedTime = 0.0f;       // 重置累计模拟时间
    simulatedCount = 0;         // 重置已完成模拟次数
    winCount = 0;             // 重置胜利次数
    winProbability = 0.0f;    // 重置胜率
    runCount = 0;             // 重置运行帧数
    isRunning_ = true;          // 恢复运行状态
}