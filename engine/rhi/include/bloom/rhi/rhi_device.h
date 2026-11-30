#ifndef RHI_DEVICE_H
#define RHI_DEVICE_H

#include <cstdint>

#include <bloom/rhi/rhi_buffer.h>
#include <bloom/rhi/rhi_command_list.h>
#include <bloom/rhi/rhi_pipeline.h>
#include <bloom/rhi/rhi_shader.h>
#include <bloom/rhi/rhi_swapchain.h>
#include <bloom/rhi/rhi_texture.h>

namespace bloom::rhi
{

    class IDevice
    {
    public:
        IDevice() = default;
        virtual ~IDevice() = default;

        // Buffer
        virtual BufferHandle CreateBuffer(const BufferInfo& info) = 0;
        virtual void DestroyBuffer(BufferHandle buffer) = 0;

        // Texture
        virtual TextureHandle CreateTexture(const TextureInfo& info) = 0;
        virtual void DestroyTexture(TextureHandle texture) = 0;

        // Shader
        virtual ShaderHandle CreateShader(const ShaderInfo& info) = 0;
        virtual void DestroyShader(ShaderHandle shader) = 0;

        // Pipeline
        virtual PipelineHandle CreateGraphicsPipeline(const GraphicsPipelineInfo& info) = 0;
        virtual PipelineHandle CreateComputePipeline(const ComputePipelineInfo& info) = 0;
        virtual void DestroyPipeline(PipelineHandle pipeline) = 0;

        // Swapchain
        virtual SwapchainHandle CreateSwapchain(const SwapchainInfo& info) = 0;
        virtual void DestroySwapchain(SwapchainHandle swapchain) = 0;
        virtual void ResizeSwapchain(SwapchainHandle swapchain, std::uint32_t width, std::uint32_t height) = 0;
        virtual Format GetSwapchainFormat(SwapchainHandle swapchain) = 0;

        // Frame
        virtual void BeginFrame() = 0;
        virtual ICommandList* GetCommandList() = 0;
        virtual void EndFrame() = 0;
        virtual void WaitIdle() = 0;
    };

} // namespace bloom::rhi

#endif // RHI_DEVICE_H