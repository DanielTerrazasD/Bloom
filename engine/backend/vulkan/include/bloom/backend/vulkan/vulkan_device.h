#ifndef VULKAN_DEVICE_H
#define VULKAN_DEVICE_H

#include <cstdint>
#include <memory>
#include <optional>

#include <bloom/backend/vulkan/vulkan_common.h>
#include <bloom/core/logger.h>
#include <bloom/rhi/rhi_device.h>

namespace bloom::backend::vulkan
{

    class VulkanInstanceImpl;

    struct RequiredQueueFamilies
    {
        bool graphics = true;
        bool compute = false;
        bool transfer = false; // Note: graphics/compute families implicitly support transfer.
        bool present = false;
    };

    struct QueueFamilyIndices
    {
        std::optional<std::uint32_t> graphics;
        std::optional<std::uint32_t> present;
        std::optional<std::uint32_t> compute;
    };

    struct PhysicalDeviceInfo
    {
        VkPhysicalDevice handle = VK_NULL_HANDLE;
        std::vector<VkExtensionProperties> supportedExtensions;
        VkPhysicalDeviceProperties properties;
        std::vector<VkQueueFamilyProperties> queueFamilyProperties;
        QueueFamilyIndices queueFamilies;

        VkPhysicalDeviceFeatures2 features;
        VkPhysicalDeviceVulkan14Features vulkan14Features;
        VkPhysicalDeviceVulkan13Features vulkan13Features;
        VkPhysicalDeviceVulkan12Features vulkan12Features;
        VkPhysicalDeviceVulkan11Features vulkan11Features;

        int score = -1;
    };

    struct PhysicalDeviceSurfaceInfo
    {
        VkPhysicalDevice physicalDevice = VK_NULL_HANDLE;
        VkSurfaceKHR surface = VK_NULL_HANDLE;

        VkSurfaceCapabilitiesKHR capabilities;
        std::vector<VkSurfaceFormatKHR> formats;
        std::vector<VkPresentModeKHR> presentModes;
    };

    struct VulkanDeviceContext
    {
        VkPhysicalDevice physicalDevice = VK_NULL_HANDLE;
        VkPhysicalDeviceProperties physicalDeviceProperties{};
        VkDevice device = VK_NULL_HANDLE;
        VkQueue queue = VK_NULL_HANDLE;
        std::uint32_t queueFamilyIndex = 0;
        VmaAllocator allocator = nullptr;
    };

    class VulkanDeviceImpl final : public rhi::IDevice
    {
    public:
        VulkanDeviceImpl(core::Logger& logger, VulkanInstanceImpl& instance);
        ~VulkanDeviceImpl() override;

        // Device
        bool Initialize(const rhi::DeviceDesc& desc) override;
        void Destroy() override;
        VkDevice GetHandle() const;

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

    private:
        void CollectPhysicalDevicesInfo();
        void EvaluatePhysicalDevices();
        void SelectPhysicalDevice();

        PhysicalDeviceInfo QueryPhysicalDeviceInfo(VkPhysicalDevice physicalDevice) const;
        PhysicalDeviceSurfaceInfo QueryPhysicalDeviceSurfaceInfo(VkPhysicalDevice physicalDevice) const;
        bool SatisfiesFeatureRequirements(const PhysicalDeviceInfo& candidate) const;
        bool SatisfiesQueueFamilyRequirements(const PhysicalDeviceInfo& candidate) const;
        void ComputeScoreOf(PhysicalDeviceInfo& candidate) const;

        void ResolveRequiredExtensions(const rhi::DeviceDesc& desc);
        void ResolveRequiredQueueFamilies(const rhi::DeviceDesc& desc);
        void FindQueueFamilies(PhysicalDeviceInfo& candidate) const;

        bool RequiredExtensionsSupported() const;

        core::Logger& m_logger;
        VulkanDeviceContext m_context;
        VulkanInstanceImpl& m_owner;
        VkSurfaceKHR m_surface = VK_NULL_HANDLE;
        std::vector<PhysicalDeviceInfo> m_physicalDevicesInfo;
        std::vector<PhysicalDeviceSurfaceInfo> m_physicalDevicesSurfaceInfo;

        std::vector<const char*> m_requiredExtensions;
        RequiredQueueFamilies m_requiredQueueFamilies;

        // HandlePool<std::unique_ptr<VulkanBufferImpl>, rhi::BufferHandle> m_buffers;
        // HandlePool<..., ...> m_;
    };

} // namespace bloom::backend::vulkan

#endif // VULKAN_DEVICE_H