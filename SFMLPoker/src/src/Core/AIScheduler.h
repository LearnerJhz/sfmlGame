#pragma once
#include <chrono>
#include "../Logger/Logger.h"
// 动态调整每帧模拟次数 在指定时间内完成目标模拟总量 支持动态调整参数
class AIScheduler {
public:
    AIScheduler() {}

    void restart();                         // 重置调度器状态并启动
    bool isDone() const;
    void tick(double deltaTime);            // 每帧更新调度器状态，距离上一帧的时间间隔
    void log();                             // debug

    //------------------------- 运行时参数调整接口 -------------------------

    void updateWinCount(size_t count) { winCount += count; } // 设置帧率（用于帧数预估，不低于1帧/秒）
    void stop() { isRunning_ = false; }
    float getWinProb();                     // 注意除0错误，当帧率极低时可能会有模拟的次数问题
    bool isRunning() const { return isRunning_; }

    size_t advisedSimulations();            // 获取本帧建议执行的模拟次数，并且更新内部的 simulatedCount

private:
    float   maxDuration = 2.0f;          // 最大模拟时长
    float   simulatedTime = 0.0f;          // 累计模拟时间
    size_t  totalSimulations = 10000;       // 设置最大次数，结果趋于稳定后继续模拟意义不大
    size_t  simulatedCount = 0;            // 当前已完成的模拟次数
    size_t  winCount = 0;            // 胜利累计次数，可能会爆次数？
    float   winProbability = 0.f;          // 模拟完成后计算出的胜率
    int     runCount = 0;            // 模拟轮数，用于信息统计
    float   frameRate = 60.f;         // 预估帧率（单位：FPS）

    // 这个是有必要的：假设锁帧120，但实际只能跑60帧，每帧 targetTime 就很小，
    // 会导致你没有时间做模拟决策；minPerFrame 是一个经验参数。
    size_t  minPerFrame = 50;           // 每帧最少模拟次数
    size_t  maxPerFrame = 500;          // 每帧最多模拟次数（用于控制波动）
    bool    isRunning_ = true;    
};

