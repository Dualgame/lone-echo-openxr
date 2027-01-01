#pragma once

#include "engine/libs/containers/cflags.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine {
class CAnimationSystem {
public:
    ::NRadEngine::CFlagsT<unsigned int,1> animopts;
    float timescale;
    RAD_LONG sequentialtracker;
    ::NRadEngine::SPad<4> pad_;
private:
    static void InstallFactories();
    static void UninstallFactories();
public:
    int Initialize();
    int Shutdown();
    unsigned int DisableAnimation() const;
    unsigned int IsAnimationPaused() const;
    unsigned int DisabledAnimationCompression() const;
    unsigned int AnimTracking() const;
    unsigned int AnimCmdBuffersOptimize() const;
    unsigned int AnimCmdBuffersParallel() const;
    unsigned int AnimCmdBuffersPurgeBlends() const;
    unsigned int AnimCmdBuffersPurgeSQuadBlends() const;
    unsigned int AnimCmdBuffersPurgeIK() const;
    unsigned int AnimCmdBuffersPropagateMasks() const;
    float AnimTimeScale() const;
    void SetDisableAnimation(unsigned int);
    void PauseAnimation(unsigned int);
    void StartFrame();
    void EndFrame();
    unsigned int GetGlobalSequential();
};
}
static_assert(sizeof(::NRadEngine::CAnimationSystem) == 16, "sizeof NRadEngine::CAnimationSystem");
static_assert(offsetof(::NRadEngine::CAnimationSystem, animopts) == 0, "offsetof NRadEngine::CAnimationSystem::animopts");
static_assert(offsetof(::NRadEngine::CAnimationSystem, timescale) == 4, "offsetof NRadEngine::CAnimationSystem::timescale");
static_assert(offsetof(::NRadEngine::CAnimationSystem, sequentialtracker) == 8, "offsetof NRadEngine::CAnimationSystem::sequentialtracker");
static_assert(offsetof(::NRadEngine::CAnimationSystem, pad_) == 12, "offsetof NRadEngine::CAnimationSystem::pad_");

#include "engine/libs/os/thread/csysthread.h"
namespace NRadEngine {
inline unsigned int CAnimationSystem::GetGlobalSequential() { return CSysThread::AtomicIncrementVariable32(&sequentialtracker); }
}

inline unsigned int NRadEngine::CAnimationSystem::AnimCmdBuffersOptimize() const { return animopts.True(16); }
inline unsigned int NRadEngine::CAnimationSystem::AnimCmdBuffersPropagateMasks() const { return animopts.True(256); }
inline unsigned int NRadEngine::CAnimationSystem::AnimCmdBuffersPurgeBlends() const { return animopts.True(32); }
inline unsigned int NRadEngine::CAnimationSystem::AnimCmdBuffersPurgeIK() const { return animopts.True(128); }
inline unsigned int NRadEngine::CAnimationSystem::AnimCmdBuffersPurgeSQuadBlends() const { return animopts.True(64); }
inline float NRadEngine::CAnimationSystem::AnimTimeScale() const { return timescale; }
inline unsigned int NRadEngine::CAnimationSystem::DisableAnimation() const { return animopts.True(1); }
inline unsigned int NRadEngine::CAnimationSystem::DisabledAnimationCompression() const { return animopts.True(4); }
inline unsigned int NRadEngine::CAnimationSystem::IsAnimationPaused() const { return animopts.True(2); }
