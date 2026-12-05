#ifndef VULKAN_DEVICE_H
#define VULKAN_DEVICE_H

#include <cstdint>
#include <memory>

#include <bloom/rhi/rhi_device.h>
#include <bloom/backend/vulkan/vulkan_common.h>

namespace bloom::backend::vulkan
{
    struct VulkanDevice
    {
        VkDevice device = VK_NULL_HANDLE;
        VkPhysicalDevice physicalDevice = VK_NULL_HANDLE;
    };

    class VulkanDeviceImpl final : public rhi::IDevice
    {
    public:
        VulkanDeviceImpl() = default;
        ~VulkanDeviceImpl() override = default;

        // Device
        bool Initialize(const rhi::DeviceDesc& desc) override;
        void Destroy() override;

        // Buffer
        rhi::BufferHandle CreateBuffer(const rhi::BufferDesc& desc) override;
        void DestroyBuffer(rhi::BufferHandle buffer) override;

        // Texture
        rhi::TextureHandle CreateTexture(const rhi::TextureDesc& desc) override;
        void DestroyTexture(rhi::TextureHandle texture) override;

        // Shader
        rhi::ShaderHandle CreateShader(const rhi::ShaderDesc& desc) override;
        void DestroyShader(rhi::ShaderHandle shader) override;

        // Pipeline
        rhi::PipelineHandle CreateGraphicsPipeline(const rhi::GraphicsPipelineDesc& desc) override;
        rhi::PipelineHandle CreateComputePipeline(const rhi::ComputePipelineDesc& desc) override;
        void DestroyPipeline(rhi::PipelineHandle pipeline) override;

        // Swapchain
        rhi::SwapchainHandle CreateSwapchain(const rhi::SwapchainDesc& desc) override;
        void DestroySwapchain(rhi::SwapchainHandle swapchain) override;
        void ResizeSwapchain(rhi::SwapchainHandle swapchain, std::uint32_t width,
                             std::uint32_t height) override;
        rhi::Format GetSwapchainFormat(rhi::SwapchainHandle swapchain) override;

        // Frame
        void BeginFrame() override;
        rhi::ICommandList* GetCommandList() override;
        void EndFrame() override;
        void WaitIdle() override;
    };

} // namespace bloom::backend::vulkan

#endif // VULKAN_DEVICE_H