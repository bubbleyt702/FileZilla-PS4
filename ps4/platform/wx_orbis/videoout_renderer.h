#pragma once

#include <cstddef>
#include <cstdint>

#include <orbis/VideoOut.h>
#include <orbis/libkernel.h>

// Minimal CPU-framebuffer presentation layer for the wxWidgets Orbis port.
// This is a platform adapter, not a wxWidgets device context yet.
class VideoOutRenderer {
public:
    static constexpr int kWidth = 1920;
    static constexpr int kHeight = 1080;
    static constexpr int kBytesPerPixel = 4;
    static constexpr int kBufferCount = 2;

    VideoOutRenderer();
    ~VideoOutRenderer();

    VideoOutRenderer(const VideoOutRenderer&) = delete;
    VideoOutRenderer& operator=(const VideoOutRenderer&) = delete;

    bool Initialize();
    void Shutdown();

    void Clear(uint32_t argb);
    void FillRect(int x, int y, int width, int height, uint32_t argb);
    bool Present();

    bool IsInitialized() const { return initialized_; }
    int Width() const { return kWidth; }
    int Height() const { return kHeight; }

private:
    bool AllocateFrameMemory();
    bool RegisterFrameBuffers();
    bool WaitForFlip(int64_t flipArg);

    int videoHandle_;
    OrbisKernelEqueue flipQueue_;
    OrbisVideoOutBufferAttribute bufferAttribute_;
    void* videoMemory_;
    off_t directMemoryOffset_;
    size_t directMemoryAllocationSize_;
    uint32_t* frameBuffers_[kBufferCount];
    int activeBuffer_;
    int64_t nextFlipArg_;
    bool flipQueueCreated_;
    bool buffersRegistered_;
    bool initialized_;
};
