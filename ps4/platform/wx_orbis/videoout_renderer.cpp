#include "videoout_renderer.h"

#include <cstring>

namespace {
constexpr size_t kDirectMemoryAlignment = 0x200000;
constexpr uint32_t kFramebufferPixelFormat = 0x80000000;
constexpr uint32_t kFramebufferTilingLinear = 1;
constexpr uint32_t kFramebufferAspect16x9 = 0;
constexpr int kFlipModeVsync = ORBIS_VIDEO_OUT_FLIP_VSYNC;
constexpr size_t kFrameBytes =
    static_cast<size_t>(VideoOutRenderer::kWidth) *
    static_cast<size_t>(VideoOutRenderer::kHeight) *
    static_cast<size_t>(VideoOutRenderer::kBytesPerPixel);
}

VideoOutRenderer::VideoOutRenderer()
    : videoHandle_(-1),
      flipQueue_{},
      bufferAttribute_{},
      videoMemory_(nullptr),
      directMemoryOffset_(0),
      directMemoryAllocationSize_(0),
      frameBuffers_{nullptr, nullptr},
      activeBuffer_(0),
      nextFlipArg_(1),
      flipQueueCreated_(false),
      buffersRegistered_(false),
      initialized_(false) {
}

VideoOutRenderer::~VideoOutRenderer() {
    Shutdown();
}

bool VideoOutRenderer::Initialize() {
    if (initialized_) {
        return true;
    }

    videoHandle_ = sceVideoOutOpen(
        ORBIS_VIDEO_USER_MAIN, ORBIS_VIDEO_OUT_BUS_MAIN, 0, nullptr);
    if (videoHandle_ < 0) {
        Shutdown();
        return false;
    }

    if (sceKernelCreateEqueue(&flipQueue_, "filezilla-videoout") < 0) {
        Shutdown();
        return false;
    }
    flipQueueCreated_ = true;

    if (sceVideoOutAddFlipEvent(flipQueue_, videoHandle_, nullptr) < 0) {
        Shutdown();
        return false;
    }

    if (!AllocateFrameMemory() || !RegisterFrameBuffers()) {
        Shutdown();
        return false;
    }

    // OpenOrbis' graphics sample uses 0 for the normal 60 Hz flip rate.
    sceVideoOutSetFlipRate(videoHandle_, 0);
    activeBuffer_ = 0;
    nextFlipArg_ = 1;
    initialized_ = true;
    Clear(0xFF101820);
    return true;
}

bool VideoOutRenderer::AllocateFrameMemory() {
    const size_t requestedBytes = kFrameBytes * kBufferCount;
    directMemoryAllocationSize_ =
        (requestedBytes + kDirectMemoryAlignment - 1) /
        kDirectMemoryAlignment * kDirectMemoryAlignment;

    const int allocationResult = sceKernelAllocateDirectMemory(
        0,
        sceKernelGetDirectMemorySize(),
        directMemoryAllocationSize_,
        kDirectMemoryAlignment,
        3,
        &directMemoryOffset_);
    if (allocationResult < 0) {
        directMemoryAllocationSize_ = 0;
        return false;
    }

    const int mapResult = sceKernelMapDirectMemory(
        &videoMemory_,
        directMemoryAllocationSize_,
        0x33,
        0,
        directMemoryOffset_,
        kDirectMemoryAlignment);
    if (mapResult < 0) {
        sceKernelReleaseDirectMemory(
            directMemoryOffset_, directMemoryAllocationSize_);
        directMemoryOffset_ = 0;
        directMemoryAllocationSize_ = 0;
        videoMemory_ = nullptr;
        return false;
    }

    auto* base = static_cast<uint8_t*>(videoMemory_);
    frameBuffers_[0] = reinterpret_cast<uint32_t*>(base);
    frameBuffers_[1] = reinterpret_cast<uint32_t*>(base + kFrameBytes);
    std::memset(videoMemory_, 0, requestedBytes);
    return true;
}

bool VideoOutRenderer::RegisterFrameBuffers() {
    // Match the linear CPU-framebuffer setup used by OpenOrbis' graphics sample.
    sceVideoOutSetBufferAttribute(
        &bufferAttribute_,
        kFramebufferPixelFormat,
        kFramebufferTilingLinear,
        kFramebufferAspect16x9,
        kWidth,
        kHeight,
        kWidth);

    void* buffers[kBufferCount] = {
        frameBuffers_[0],
        frameBuffers_[1]
    };

    if (sceVideoOutRegisterBuffers(
            videoHandle_, 0, buffers, kBufferCount, &bufferAttribute_) != 0) {
        return false;
    }

    buffersRegistered_ = true;
    return true;
}

void VideoOutRenderer::Clear(uint32_t pixelValue) {
    FillRect(0, 0, kWidth, kHeight, pixelValue);
}

void VideoOutRenderer::FillRect(
    int x, int y, int width, int height, uint32_t pixelValue) {
    if (!initialized_ && videoMemory_ == nullptr) {
        return;
    }
    if (width <= 0 || height <= 0) {
        return;
    }

    const int left = (x < 0) ? 0 : x;
    const int top = (y < 0) ? 0 : y;
    const int right = (x + width > kWidth) ? kWidth : x + width;
    const int bottom = (y + height > kHeight) ? kHeight : y + height;
    if (left >= right || top >= bottom) {
        return;
    }

    uint32_t* pixels = frameBuffers_[activeBuffer_];
    for (int row = top; row < bottom; ++row) {
        uint32_t* destination = pixels + row * kWidth + left;
        for (int column = left; column < right; ++column) {
            *destination++ = pixelValue;
        }
    }
}

bool VideoOutRenderer::WaitForFlip(int64_t flipArg) {
    for (;;) {
        OrbisVideoOutFlipStatus status{};
        if (sceVideoOutGetFlipStatus(videoHandle_, &status) < 0) {
            return false;
        }

        // Use >= so a later completed flip cannot leave us waiting forever
        // if the event queue reports more than one completion at once.
        if (status.flipArg >= flipArg) {
            return true;
        }

        OrbisKernelEvent event{};
        int eventCount = 0;
        if (sceKernelWaitEqueue(
                flipQueue_, &event, 1, &eventCount, nullptr) < 0) {
            return false;
        }
    }
}

bool VideoOutRenderer::Present() {
    if (!initialized_) {
        return false;
    }

    const int64_t submittedFlipArg = nextFlipArg_++;
    if (sceVideoOutSubmitFlip(
            videoHandle_,
            activeBuffer_,
            kFlipModeVsync,
            submittedFlipArg) < 0) {
        return false;
    }

    if (!WaitForFlip(submittedFlipArg)) {
        return false;
    }

    activeBuffer_ = (activeBuffer_ + 1) % kBufferCount;
    return true;
}

void VideoOutRenderer::Shutdown() {
    initialized_ = false;

    if (buffersRegistered_ && videoHandle_ >= 0) {
        sceVideoOutUnregisterBuffers(videoHandle_, 0);
        buffersRegistered_ = false;
    }

    if (flipQueueCreated_) {
        sceKernelDeleteEqueue(flipQueue_);
        flipQueueCreated_ = false;
    }

    if (videoHandle_ >= 0) {
        sceVideoOutClose(videoHandle_);
        videoHandle_ = -1;
    }

    if (directMemoryAllocationSize_ != 0) {
        if (videoMemory_ != nullptr) {
            sceKernelMunmap(videoMemory_, directMemoryAllocationSize_);
        }
        sceKernelReleaseDirectMemory(
            directMemoryOffset_, directMemoryAllocationSize_);
    }

    videoMemory_ = nullptr;
    directMemoryOffset_ = 0;
    directMemoryAllocationSize_ = 0;
    frameBuffers_[0] = nullptr;
    frameBuffers_[1] = nullptr;
    activeBuffer_ = 0;
    nextFlipArg_ = 1;
}
