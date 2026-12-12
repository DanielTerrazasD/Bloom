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

        if (m_context.physicalDevice.handle != VK_NULL_HANDLE)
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

        CollectPhysicalDevicesInfo();
        EvaluatePhysicalDevices();
        SelectPhysicalDevice();

        if (m_context.physicalDevice.handle == VK_NULL_HANDLE)
        {
            m_logger.Error("Failed to select a suitable Vulkan Physical Device.");
            return false;
        }

        // Report Physical Device selection
        m_logger.Debug("Selected Physical Device: {}", static_cast<void*>(m_context.physicalDevice.handle));
        m_logger.Debug("    Name: {}", m_context.physicalDevice.properties.deviceName);
        m_logger.Debug("    Type: {}", static_cast<int>(m_context.physicalDevice.properties.deviceType));
        m_logger.Debug("    API Version: {}", m_context.physicalDevice.properties.apiVersion);

        InitializeQueues();
        InitializeFeatures();

        auto createInfo = FillDeviceCreateInfo(desc);
        VK_CHECK(vkCreateDevice(m_context.physicalDevice.handle, &createInfo, nullptr, &m_context.device));
        m_logger.Trace("Created Device Handle: {}", static_cast<void*>(GetDeviceHandle()));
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
            m_logger.Trace("Destroy Device Handle: {}", static_cast<void*>(GetDeviceHandle()));
            vkDestroyDevice(m_context.device, nullptr);
            m_context.device = VK_NULL_HANDLE;
        }
    }

    VkDevice VulkanDeviceImpl::GetDeviceHandle() const
    {
        return m_context.device;
    }

    VkPhysicalDevice VulkanDeviceImpl::GetPhysicalDeviceHandle() const
    {
        return m_context.physicalDevice.handle;
    }

    VkSurfaceKHR VulkanDeviceImpl::GetSurfaceHandle() const
    {
        return m_surface;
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

    void VulkanDeviceImpl::EvaluatePhysicalDevices()
    {
        for (auto& deviceInfo : m_physicalDevicesInfo)
        {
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
            m_context.physicalDevice = *bestDevice;
        }
    }

    void VulkanDeviceImpl::ResolveExtensions(const rhi::DeviceDesc& desc)
    {
        m_requiredExtensions.clear();

        if (desc.required.presentation)
            m_requiredExtensions.push_back(VK_KHR_SWAPCHAIN_EXTENSION_NAME);
    }

    void VulkanDeviceImpl::InitializeQueues()
    {
        // Select the first queue that supports both graphics and presentation.
        for (const auto& queueCapabilities : m_context.physicalDevice.queueCapabilities)
        {
            if (queueCapabilities.IsGraphics() && queueCapabilities.IsPresent())
            {
                m_requiredQueues.queues.push_back(queueCapabilities);
                break;
            }
        }

        // Fill VkDeviceQueueCreateInfo for the required queues.
        for (const auto& queue : m_requiredQueues.queues)
        {
            VkDeviceQueueCreateInfo queueCreateInfo{};
            queueCreateInfo.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
            queueCreateInfo.queueFamilyIndex = queue.familyIndex;
            queueCreateInfo.queueCount = 1;
            float queuePriority = 1.0f;
            queueCreateInfo.pQueuePriorities = &queuePriority;
            m_requiredQueues.queueCreateInfos.push_back(queueCreateInfo);
        }
    }

    void VulkanDeviceImpl::InitializeFeatures()
    {
        // Enable Vulkan 1.4 features.
        m_requiredFeatures.vulkan14Features.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_4_FEATURES;

        // Enable Vulkan 1.3 features.
        VkPhysicalDeviceVulkan13Features vulkan13Features{};
        m_requiredFeatures.vulkan13Features.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES;
        m_requiredFeatures.vulkan13Features.pNext = &m_requiredFeatures.vulkan14Features;

        // Enable Vulkan 1.2 features.
        VkPhysicalDeviceVulkan12Features vulkan12Features{};
        m_requiredFeatures.vulkan12Features.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES;
        m_requiredFeatures.vulkan12Features.pNext = &m_requiredFeatures.vulkan13Features;

        // Enable Vulkan 1.1 features.
        VkPhysicalDeviceVulkan11Features vulkan11Features{};
        m_requiredFeatures.vulkan11Features.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_1_FEATURES;
        m_requiredFeatures.vulkan11Features.pNext = &m_requiredFeatures.vulkan12Features;

        // Enable Vulkan 1.0 features.
        m_requiredFeatures.features.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2;
        m_requiredFeatures.features.pNext = &m_requiredFeatures.vulkan11Features;
    }

    PhysicalDeviceInfo VulkanDeviceImpl::QueryPhysicalDeviceInfo(VkPhysicalDevice physicalDevice) const
    {
        PhysicalDeviceInfo info{};

        // Initialize handle.
        info.handle = physicalDevice;

        // Query physical device properties.
        vkGetPhysicalDeviceProperties(physicalDevice, &info.properties);

        // Query physical device features.
        info.f.vulkan14Features.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_4_FEATURES;
        info.f.vulkan13Features.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES;
        info.f.vulkan13Features.pNext = &info.f.vulkan14Features;
        info.f.vulkan12Features.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES;
        info.f.vulkan12Features.pNext = &info.f.vulkan13Features;
        info.f.vulkan11Features.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_1_FEATURES;
        info.f.vulkan11Features.pNext = &info.f.vulkan12Features;

        info.f.features.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2;
        info.f.features.pNext = &info.f.vulkan11Features;
        vkGetPhysicalDeviceFeatures2(physicalDevice, &info.f.features);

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

        for (size_t i = 0; i < info.queueFamilyProperties.size(); ++i)
        {
            QueueCapabilities capabilities{};
            capabilities.flags = info.queueFamilyProperties[i].queueFlags;
            capabilities.familyIndex = static_cast<std::uint32_t>(i);

            if (m_surface != VK_NULL_HANDLE)
            {
                VkBool32 presentSupport = VK_FALSE;
                vkGetPhysicalDeviceSurfaceSupportKHR(physicalDevice, static_cast<std::uint32_t>(i), m_surface,
                                                     &presentSupport);
                capabilities.present = presentSupport;
            }

            info.queueCapabilities.push_back(capabilities);
        }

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

    VkDeviceCreateInfo VulkanDeviceImpl::FillDeviceCreateInfo(const rhi::DeviceDesc& desc) const
    {
        // Device create info for creating the logical device.
        VkDeviceCreateInfo createInfo{};
        createInfo.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
        createInfo.pNext = &m_requiredFeatures;
        createInfo.flags = 0;
        createInfo.queueCreateInfoCount =
            static_cast<std::uint32_t>(m_requiredQueues.queueCreateInfos.size());
        createInfo.pQueueCreateInfos = m_requiredQueues.queueCreateInfos.data();
        createInfo.enabledExtensionCount = static_cast<std::uint32_t>(m_requiredExtensions.size());
        createInfo.ppEnabledExtensionNames = m_requiredExtensions.data();
        createInfo.pEnabledFeatures = nullptr;
        return createInfo;
    }

} // namespace bloom::backend::vulkan
