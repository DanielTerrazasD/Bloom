#ifndef RHI_DEVICE_H
#define RHI_DEVICE_H

#include <cstdint>
#include <functional>
#include <optional>

#include <bloom/rhi/rhi_buffer.h>
#include <bloom/rhi/rhi_command_list.h>
#include <bloom/rhi/rhi_pipeline.h>
#include <bloom/rhi/rhi_shader.h>
#include <bloom/rhi/rhi_swapchain.h>
#include <bloom/rhi/rhi_texture.h>
#include <bloom/rhi/rhi_surface.h>

namespace bloom::rhi
{
    using DeviceHandle = Handle<struct DeviceTag>;
    using CreateSurfaceFunc = std::function<std::uint64_t(void* instance)>;

    struct DeviceCapabilities
    {
        bool presentation = true;
        // bool asyncCompute  = false;  // dedicated compute queue
        // bool asyncTransfer = false;  // dedicated DMA/copy queue
    };

    struct DeviceDesc
    {
        std::uint32_t framesInFlight = 2;
        CreateSurfaceFunc createSurface;
        std::vector<const char*> requiredExtensions;
        std::optional<rhi::SurfaceHandle> surface;

        DeviceCapabilities required;
        // DeviceCapabilities optional;
    };

    struct IDevice
    {
        IDevice() = default;
        virtual ~IDevice() = default;

        // Device
        virtual bool Initialize(const DeviceDesc& desc) = 0;
        virtual void Destroy() = 0;

        // Buffer
        virtual BufferHandle CreateBuffer(const BufferDesc& desc) = 0;
        virtual void DestroyBuffer(BufferHandle buffer) = 0;

        // Texture
        virtual TextureHandle CreateTexture(const TextureDesc& desc) = 0;
        virtual void DestroyTexture(TextureHandle texture) = 0;

        // Shader
        virtual ShaderHandle CreateShader(const ShaderDesc& desc) = 0;
        virtual void DestroyShader(ShaderHandle shader) = 0;

        // Pipeline
        virtual PipelineHandle CreateGraphicsPipeline(const GraphicsPipelineDesc& desc) = 0;
        virtual PipelineHandle CreateComputePipeline(const ComputePipelineDesc& desc) = 0;
        virtual void DestroyPipeline(PipelineHandle pipeline) = 0;

        // Swapchain
        virtual SwapchainHandle CreateSwapchain(const SwapchainDesc& desc) = 0;
        virtual void DestroySwapchain(SwapchainHandle swapchain) = 0;
        virtual void ResizeSwapchain(SwapchainHandle swapchain, std::uint32_t width,
                                     std::uint32_t height) = 0;
        virtual Format GetSwapchainFormat(SwapchainHandle swapchain) = 0;

        // Frame
        virtual void BeginFrame() = 0;
        virtual ICommandList* GetCommandList() = 0;
        virtual void EndFrame() = 0;
        virtual void WaitIdle() = 0;
    };

} // namespace bloom::rhi

#endif // RHI_DEVICE_H