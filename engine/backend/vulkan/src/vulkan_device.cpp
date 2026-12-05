#include <bloom/backend/vulkan/vulkan_device.h>

namespace bloom::backend::vulkan
{
    VulkanDeviceImpl::VulkanDeviceImpl(core::Logger& logger) : m_logger(logger) {}

    VulkanDeviceImpl::~VulkanDeviceImpl()
    {
        Destroy();
    }

    bool VulkanDeviceImpl::Initialize(const rhi::DeviceDesc& desc)
    {
        // Initialize the Vulkan device here
        m_logger.Trace("VulkanDeviceImpl::Initialize");
        return true;
    }

    void VulkanDeviceImpl::Destroy()
    {
        // Destroy the Vulkan device here
        m_logger.Trace("VulkanDeviceImpl::Destroy");
        m_logger.Trace("Destroy Device Handle: {}", static_cast<void*>(GetHandle()));
    }

    VkDevice VulkanDeviceImpl::GetHandle() const
    {
        return m_context.device;
    }

    rhi::BufferHandle VulkanDeviceImpl::CreateBuffer(const rhi::BufferDesc& desc)
    {
        // Create the Vulkan buffer here
        return rhi::BufferHandle{};
    }

    void VulkanDeviceImpl::DestroyBuffer(rhi::BufferHandle buffer)
    {
        // Destroy the Vulkan buffer here
    }

    rhi::TextureHandle VulkanDeviceImpl::CreateTexture(const rhi::TextureDesc& desc)
    {
        // Create the Vulkan texture here
        return rhi::TextureHandle{};
    }

    void VulkanDeviceImpl::DestroyTexture(rhi::TextureHandle texture)
    {
        // Destroy the Vulkan texture here
    }

    rhi::ShaderHandle VulkanDeviceImpl::CreateShader(const rhi::ShaderDesc& desc)
    {
        // Create the Vulkan shader here
        return rhi::ShaderHandle{};
    }

    void VulkanDeviceImpl::DestroyShader(rhi::ShaderHandle shader)
    {
        // Destroy the Vulkan shader here
    }

    rhi::PipelineHandle VulkanDeviceImpl::CreateGraphicsPipeline(const rhi::GraphicsPipelineDesc& desc)
    {
        // Create the Vulkan graphics pipeline here
        return rhi::PipelineHandle{};
    }

    rhi::PipelineHandle VulkanDeviceImpl::CreateComputePipeline(const rhi::ComputePipelineDesc& desc)
    {
        // Create the Vulkan compute pipeline here
        return rhi::PipelineHandle{};
    }

    void VulkanDeviceImpl::DestroyPipeline(rhi::PipelineHandle pipeline)
    {
        // Destroy the Vulkan pipeline here
    }

    rhi::SwapchainHandle VulkanDeviceImpl::CreateSwapchain(const rhi::SwapchainDesc& desc)
    {
        // Create the Vulkan swapchain here
        return rhi::SwapchainHandle{};
    }

    void VulkanDeviceImpl::DestroySwapchain(rhi::SwapchainHandle swapchain)
    {
        // Destroy the Vulkan swapchain here
    }

    void VulkanDeviceImpl::ResizeSwapchain(rhi::SwapchainHandle swapchain, std::uint32_t width,
                                           std::uint32_t height)
    {
        // Resize the Vulkan swapchain here
    }

    rhi::Format VulkanDeviceImpl::GetSwapchainFormat(rhi::SwapchainHandle swapchain)
    {
        // Get the Vulkan swapchain format here
        return rhi::Format{};
    }

    void VulkanDeviceImpl::BeginFrame()
    {
        // Begin the Vulkan frame here
    }

    rhi::ICommandList* VulkanDeviceImpl::GetCommandList()
    {
        // Get the Vulkan command list here
        return nullptr;
    }

    void VulkanDeviceImpl::EndFrame()
    {
        // End the Vulkan frame here
    }

    void VulkanDeviceImpl::WaitIdle()
    {
        // Wait for the Vulkan device to be idle here
    }

} // namespace bloom::backend::vulkan
