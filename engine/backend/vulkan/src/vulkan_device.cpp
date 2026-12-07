#include <bloom/backend/vulkan/vulkan_device.h>
#include <bloom/backend/vulkan/vulkan_instance.h>

namespace bloom::backend::vulkan
{
    VulkanDeviceImpl::VulkanDeviceImpl(core::Logger& logger, VulkanInstanceImpl& instance)
        : m_logger(logger), m_owner(instance)
    {
    }

    VulkanDeviceImpl::~VulkanDeviceImpl()
    {
        Destroy();
    }

    bool VulkanDeviceImpl::Initialize(const rhi::DeviceDesc& desc)
    {
        // Initialize the Vulkan device here
        m_logger.Trace("VulkanDeviceImpl::Initialize");

        if (m_context.physicalDevice != VK_NULL_HANDLE)
        {
            m_logger.Warn("Vulkan Physical Device already initialized.");
            return true;
        }

        if (m_context.device != VK_NULL_HANDLE)
        {
            m_logger.Warn("Vulkan Logical Device already initialized.");
            return true;
        }

        if (desc.required.presentation && !desc.surface.has_value())
        {
            m_logger.Error("DeviceDesc requires presentation but no surface was provided.");
            return false;
        }

        // Surface. std::nullopt means headless mode (no surface).
        if (desc.surface.has_value())
            m_surface = m_owner.GetSurfaceHandle(desc.surface.value());

        ResolveRequiredExtensions(desc);
        ResolveRequiredQueueFamilies(desc);

        CollectPhysicalDevicesInfo();

        if (!RequiredExtensionsSupported())
        {
            m_logger.Error("Required Vulkan extensions are not supported.");
            return false;
        }

        EvaluatePhysicalDevices();
        SelectPhysicalDevice();

        if (m_context.physicalDevice == VK_NULL_HANDLE)
        {
            m_logger.Error("Failed to select a suitable Vulkan Physical Device.");
            return false;
        }

        // Report Physical Device selection
        m_logger.Debug("Selected Physical Device: {}", static_cast<void*>(m_context.physicalDevice));
        m_logger.Debug("    Name: {}", m_context.physicalDeviceProperties.deviceName);
        m_logger.Debug("    Type: {}", static_cast<int>(m_context.physicalDeviceProperties.deviceType));
        m_logger.Debug("    API Version: {}", m_context.physicalDeviceProperties.apiVersion);

        m_logger.Trace("Created Device Handle: {}", static_cast<void*>(GetHandle()));
        return true;
    }

    void VulkanDeviceImpl::Destroy()
    {
        // Destroy the Vulkan device here
        m_logger.Trace("VulkanDeviceImpl::Destroy");
        if (m_context.device != VK_NULL_HANDLE)
        {
            // Free Command Buffers. (If individually allocated)
            // Destroy Command Pools.

            // Destroy synchronization objects.
            // Fences.
            // Semaphores.
            // Events.

            // Destroy Query Pools.

            // Destroy Pipelines.
            // Destroy Pipeline Cache.
            // Destroy Pipeline Layouts.

            // Free Descriptor Sets. (If individually allocated)
            // Destroy Descriptor Pools.
            // Destroy Descriptor Set Layouts.

            // Destroy Framebuffers.
            // Destroy Render Passes. (If used)

            // Destroy Image Views.
            // Destroy Samplers.
            // Destroy Buffer Views.
            // Destroy Images.
            // Destroy Buffers.

            // Free Device Memory. (If used)

            // Destroy Swapchains.

            // Destroy Device.
            m_logger.Trace("Destroy Device Handle: {}", static_cast<void*>(GetHandle()));
            vkDestroyDevice(m_context.device, nullptr);
            m_context.device = VK_NULL_HANDLE;
        }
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

    void VulkanDeviceImpl::CollectPhysicalDevicesInfo()
    {
        std::uint32_t deviceCount = 0;
        vkEnumeratePhysicalDevices(m_owner.GetHandle(), &deviceCount, nullptr);
        std::vector<VkPhysicalDevice> devices(deviceCount);
        vkEnumeratePhysicalDevices(m_owner.GetHandle(), &deviceCount, devices.data());

        if (deviceCount == 0)
        {
            m_logger.Error("No Vulkan physical devices found.");
            return;
        }

        for (const auto& device : devices)
        {
            auto deviceInfo = QueryPhysicalDeviceInfo(device);
            if (deviceInfo.handle != VK_NULL_HANDLE)
                m_physicalDevicesInfo.push_back(std::move(deviceInfo));

            auto surfaceInfo = QueryPhysicalDeviceSurfaceInfo(device);
            if (surfaceInfo.physicalDevice != VK_NULL_HANDLE)
                m_physicalDevicesSurfaceInfo.push_back(std::move(surfaceInfo));
        }
    }

    PhysicalDeviceInfo VulkanDeviceImpl::QueryPhysicalDeviceInfo(VkPhysicalDevice physicalDevice) const
    {
        PhysicalDeviceInfo info{};

        // Initialize handle.
        info.handle = physicalDevice;

        // Query physical device properties.
        vkGetPhysicalDeviceProperties(physicalDevice, &info.properties);

        // Query physical device features.
        info.vulkan14Features.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_4_FEATURES;
        info.vulkan13Features.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES;
        info.vulkan13Features.pNext = &info.vulkan14Features;
        info.vulkan12Features.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES;
        info.vulkan12Features.pNext = &info.vulkan13Features;
        info.vulkan11Features.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_1_FEATURES;
        info.vulkan11Features.pNext = &info.vulkan12Features;

        info.features.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2;
        info.features.pNext = &info.vulkan11Features;
        vkGetPhysicalDeviceFeatures2(physicalDevice, &info.features);

        // Query supported device extensions.
        std::uint32_t extensionCount = 0;
        vkEnumerateDeviceExtensionProperties(physicalDevice, nullptr, &extensionCount, nullptr);
        info.supportedExtensions.resize(extensionCount);
        vkEnumerateDeviceExtensionProperties(physicalDevice, nullptr, &extensionCount,
                                             info.supportedExtensions.data());

        // Query queue family properties.
        std::uint32_t familyCount = 0;
        vkGetPhysicalDeviceQueueFamilyProperties(physicalDevice, &familyCount, nullptr);
        info.queueFamilyProperties.resize(familyCount);
        vkGetPhysicalDeviceQueueFamilyProperties(physicalDevice, &familyCount,
                                                 info.queueFamilyProperties.data());

        // Clean up pNext chain to avoid dangling pointers.
        info.vulkan11Features.pNext = nullptr;
        info.vulkan12Features.pNext = nullptr;
        info.vulkan13Features.pNext = nullptr;
        info.vulkan14Features.pNext = nullptr;

        return info;
    }

    PhysicalDeviceSurfaceInfo VulkanDeviceImpl::QueryPhysicalDeviceSurfaceInfo(
        VkPhysicalDevice physicalDevice) const
    {
        PhysicalDeviceSurfaceInfo info{};

        info.physicalDevice = physicalDevice;
        info.surface = m_surface;

        vkGetPhysicalDeviceSurfaceCapabilitiesKHR(physicalDevice, m_surface, &info.capabilities);

        std::uint32_t formatCount = 0;
        vkGetPhysicalDeviceSurfaceFormatsKHR(physicalDevice, m_surface, &formatCount, nullptr);
        info.formats.resize(formatCount);
        vkGetPhysicalDeviceSurfaceFormatsKHR(physicalDevice, m_surface, &formatCount, info.formats.data());

        std::uint32_t presentModeCount = 0;
        vkGetPhysicalDeviceSurfacePresentModesKHR(physicalDevice, m_surface, &presentModeCount, nullptr);
        info.presentModes.resize(presentModeCount);
        vkGetPhysicalDeviceSurfacePresentModesKHR(physicalDevice, m_surface, &presentModeCount,
                                                  info.presentModes.data());

        return info;
    }

    void VulkanDeviceImpl::EvaluatePhysicalDevices()
    {
        for (auto& deviceInfo : m_physicalDevicesInfo)
        {
            FindQueueFamilies(deviceInfo);

            if (!SatisfiesFeatureRequirements(deviceInfo))
                continue;

            if (!SatisfiesQueueFamilyRequirements(deviceInfo))
                continue;

            ComputeScoreOf(deviceInfo);
        }
    }

    void VulkanDeviceImpl::SelectPhysicalDevice()
    {
        // Select the physical device with the highest score.
        PhysicalDeviceInfo* bestDevice = nullptr;
        for (auto& deviceInfo : m_physicalDevicesInfo)
        {
            // Candidates that failed the requirement checks keep a negative score.
            if (deviceInfo.score < 0)
                continue;

            if (!bestDevice || deviceInfo.score > bestDevice->score)
            {
                bestDevice = &deviceInfo;
            }
        }

        if (bestDevice)
        {
            m_context.physicalDevice = bestDevice->handle;
            m_context.physicalDeviceProperties = bestDevice->properties;
            if (bestDevice->queueFamilies.graphics.has_value())
                m_context.queueFamilyIndex = bestDevice->queueFamilies.graphics.value();
        }
    }

    bool VulkanDeviceImpl::SatisfiesFeatureRequirements(const PhysicalDeviceInfo& candidate) const
    {
        //
        return true;
    }

    bool VulkanDeviceImpl::SatisfiesQueueFamilyRequirements(const PhysicalDeviceInfo& candidate) const
    {
        if (m_requiredQueueFamilies.graphics && !candidate.queueFamilies.graphics.has_value())
            return false;

        if (m_requiredQueueFamilies.present && !candidate.queueFamilies.present.has_value())
            return false;

        if (m_requiredQueueFamilies.compute && !candidate.queueFamilies.compute.has_value())
            return false;

        return true;
    }

    void VulkanDeviceImpl::ComputeScoreOf(PhysicalDeviceInfo& candidate) const
    {
        int score = -1;

        // Physical Device Type:
        switch (candidate.properties.deviceType)
        {
            case VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU:
                score = 4;
                break;
            case VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU:
                score = 3;
                break;
            case VK_PHYSICAL_DEVICE_TYPE_VIRTUAL_GPU:
                score = 2;
                break;
            case VK_PHYSICAL_DEVICE_TYPE_CPU:
                score = 1;
                break;
            default:
                score = -1;
                break;
        }

        candidate.score = score;
    }

    void VulkanDeviceImpl::ResolveRequiredExtensions(const rhi::DeviceDesc& desc)
    {
        m_requiredExtensions.clear();

        if (desc.required.presentation)
            m_requiredExtensions.push_back(VK_KHR_SWAPCHAIN_EXTENSION_NAME);
    }

    void VulkanDeviceImpl::ResolveRequiredQueueFamilies(const rhi::DeviceDesc& desc)
    {
        m_requiredQueueFamilies = {};
        m_requiredQueueFamilies.graphics = true;
        m_requiredQueueFamilies.present = desc.required.presentation;
    }

    void VulkanDeviceImpl::FindQueueFamilies(PhysicalDeviceInfo& candidate) const
    {
        candidate.queueFamilies = {};

        for (std::uint32_t i = 0; i < candidate.queueFamilyProperties.size(); ++i)
        {
            const auto& props = candidate.queueFamilyProperties[i];

            VkBool32 presentSupport = VK_FALSE;
            if (m_surface != VK_NULL_HANDLE)
                vkGetPhysicalDeviceSurfaceSupportKHR(candidate.handle, i, m_surface, &presentSupport);

            if (props.queueFlags & VK_QUEUE_GRAPHICS_BIT)
            {
                // Prefer a family that supports both graphics and present,
                // so a single queue can be used for both.
                if (!candidate.queueFamilies.graphics.has_value() || presentSupport)
                    candidate.queueFamilies.graphics = i;
            }

            if (presentSupport && !candidate.queueFamilies.present.has_value())
                candidate.queueFamilies.present = i;
        }

        // If the graphics family also supports present, use it for both.
        if (candidate.queueFamilies.graphics.has_value() && candidate.queueFamilies.present.has_value())
        {
            VkBool32 presentSupport = VK_FALSE;
            vkGetPhysicalDeviceSurfaceSupportKHR(candidate.handle, candidate.queueFamilies.graphics.value(),
                                                 m_surface, &presentSupport);
            if (presentSupport)
                candidate.queueFamilies.present = candidate.queueFamilies.graphics;
        }
    }

    bool VulkanDeviceImpl::RequiredExtensionsSupported() const
    {
        return true;
    }

} // namespace bloom::backend::vulkan
