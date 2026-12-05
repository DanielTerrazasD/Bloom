#include <bloom/backend/vulkan/vulkan_instance.h>

namespace bloom::backend::vulkan
{
    namespace
    {
        VKAPI_ATTR VkBool32 VKAPI_CALL DebugCallback(VkDebugUtilsMessageSeverityFlagBitsEXT severity,
                                                     VkDebugUtilsMessageTypeFlagsEXT,
                                                     const VkDebugUtilsMessengerCallbackDataEXT* callbackData,
                                                     void* userData)
        {
            auto& logger = *static_cast<core::Logger*>(userData);
            if (callbackData == nullptr || callbackData->pMessage == nullptr)
            {
                logger.Warn("Vulkan validation message is unavailable");
                return VK_FALSE;
            }

            const char* message = callbackData->pMessage;
            try
            {
                if ((severity & VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT) != 0)
                    logger.Error(message);
                else if ((severity & VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT) != 0)
                    logger.Warn(message);
                else if ((severity & VK_DEBUG_UTILS_MESSAGE_SEVERITY_INFO_BIT_EXT) != 0)
                    logger.Info(message);
                else
                    logger.Debug(message);
            }
            catch (const std::exception& error)
            {
                std::fprintf(stderr, "Failed to log Vulkan validation message: %s\n", error.what());
            }
            catch (...)
            {
                std::fprintf(stderr, "%s", "Failed to log Vulkan validation message\n");
            }

            return VK_FALSE;
        }
    } // anonymous namespace

    VulkanInstanceImpl::VulkanInstanceImpl(core::Logger& logger) : m_logger(logger) {}

    VulkanInstanceImpl::~VulkanInstanceImpl()
    {
        Destroy();
    }

    bool VulkanInstanceImpl::Initialize(const rhi::InstanceDesc& desc)
    {
        m_logger.Trace("VulkanInstanceImpl::Initialize");

        VkApplicationInfo appInfo{};
        appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
        appInfo.pApplicationName = desc.applicationName;
        appInfo.applicationVersion = desc.applicationVersion;
        appInfo.pEngineName = desc.engineName;
        appInfo.engineVersion = desc.engineVersion;
        appInfo.apiVersion = VK_API_VERSION_1_4;
        m_context.enableValidationLayers = desc.enableValidationLayers;

        VkInstanceCreateInfo createInfo{};
        createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
        createInfo.pApplicationInfo = &appInfo;

        VkDebugUtilsMessengerCreateInfoEXT debugCreateInfo{};
        if (m_context.enableValidationLayers)
        {
            if (!SupportsLayer(VulkanInstanceImpl::kValidationLayer[0]))
            {
                m_logger.Error("Validation layer not supported: {}", VulkanInstanceImpl::kValidationLayer[0]);
                return false;
            }

            if (!SupportsExtension(VulkanInstanceImpl::kDebugUtilsExtension))
            {
                m_logger.Error("Debug utils extension not supported: {}",
                               VulkanInstanceImpl::kDebugUtilsExtension);
                return false;
            }

            debugCreateInfo.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT;
            debugCreateInfo.messageSeverity = VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT |
                                              VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT;
            // VK_DEBUG_UTILS_MESSAGE_SEVERITY_INFO_BIT_EXT
            // VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT
            debugCreateInfo.messageType = VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT |
                                          VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT |
                                          VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT;
            debugCreateInfo.pfnUserCallback = DebugCallback;
            debugCreateInfo.pUserData = &m_logger;

            createInfo.enabledLayerCount = 1;
            createInfo.ppEnabledLayerNames = VulkanInstanceImpl::kValidationLayer;
            createInfo.pNext = &debugCreateInfo;
        }

        std::vector<const char*> extensions(desc.requiredExtensions);
        if (m_context.enableValidationLayers)
        {
            extensions.push_back(VulkanInstanceImpl::kDebugUtilsExtension);
        }
        createInfo.enabledExtensionCount = static_cast<std::uint32_t>(extensions.size());
        createInfo.ppEnabledExtensionNames = extensions.data();

        VK_CHECK(vkCreateInstance(&createInfo, nullptr, &m_context.instance));
        m_logger.Trace("Created Vulkan Instance: {}", static_cast<void*>(GetHandle()));
        if (!CreateDebugUtilsMessenger(debugCreateInfo))
        {
            return false;
        }
        return true;
    }

    void VulkanInstanceImpl::Destroy()
    {
        m_logger.Trace("VulkanInstanceImpl::DestroyInstance");

        if (m_context.instance != VK_NULL_HANDLE)
        {
            // Destroy Devices.
            auto deviceHandles = m_devices.GetAll();
            for (auto handle : deviceHandles)
            {
                DestroyDevice(handle);
            }

            // Destroy Surfaces.
            auto surfaceHandles = m_surfaces.GetAll();
            for (auto handle : surfaceHandles)
            {
                DestroySurface(handle);
            }

            // Destroy Debug Utils Messenger.
            DestroyDebugUtilsMessenger();

            // Destroy Instance.
            m_logger.Trace("Destroy Instance Handle: {}", static_cast<void*>(GetHandle()));
            vkDestroyInstance(m_context.instance, nullptr);
            m_context.instance = VK_NULL_HANDLE;
        }
    }

    VkInstance VulkanInstanceImpl::GetHandle() const
    {
        return m_context.instance;
    }

    rhi::DeviceHandle VulkanInstanceImpl::CreateDevice()
    {
        m_logger.Trace("VulkanInstanceImpl::CreateDevice");
        return m_devices.Add(std::make_unique<VulkanDeviceImpl>(m_logger));
    }

    rhi::IDevice* VulkanInstanceImpl::GetDevice(rhi::DeviceHandle device)
    {
        auto deviceImpl = m_devices.Get(device);
        if (deviceImpl)
            return deviceImpl->get();

        return nullptr;
    }

    void VulkanInstanceImpl::DestroyDevice(rhi::DeviceHandle device)
    {
        m_logger.Trace("VulkanInstanceImpl::DestroyDevice");
        auto deviceImpl = m_devices.Remove(device);
        // deviceImpl goes out of scope here, which will clean up the VulkanDeviceImpl instance.
    }

    rhi::SurfaceHandle VulkanInstanceImpl::CreateSurface()
    {
        m_logger.Trace("VulkanInstanceImpl::CreateSurface");
        return m_surfaces.Add(std::make_unique<VulkanSurfaceImpl>(m_logger, m_context.instance));
    }

    rhi::ISurface* VulkanInstanceImpl::GetSurface(rhi::SurfaceHandle surface)
    {
        auto surfaceImpl = m_surfaces.Get(surface);
        if (surfaceImpl)
            return surfaceImpl->get();

        return nullptr;
    }

    void VulkanInstanceImpl::DestroySurface(rhi::SurfaceHandle surface)
    {
        m_logger.Trace("VulkanInstanceImpl::DestroySurface");
        auto surfaceImpl = m_surfaces.Remove(surface);
        // surfaceImpl goes out of scope here, which will clean up the VulkanSurfaceImpl instance.
    }

    bool VulkanInstanceImpl::SupportsExtension(const char* extensionName) const
    {
        std::uint32_t extensionCount;
        vkEnumerateInstanceExtensionProperties(nullptr, &extensionCount, nullptr);
        std::vector<VkExtensionProperties> availableExtensions(extensionCount);
        vkEnumerateInstanceExtensionProperties(nullptr, &extensionCount, availableExtensions.data());

        return std::any_of(availableExtensions.begin(), availableExtensions.end(),
                           [extensionName](const VkExtensionProperties& extension)
                           { return strcmp(extension.extensionName, extensionName) == 0; });
    }

    bool VulkanInstanceImpl::SupportsLayer(const char* layerName) const
    {
        std::uint32_t layerCount;
        vkEnumerateInstanceLayerProperties(&layerCount, nullptr);
        std::vector<VkLayerProperties> availableLayers(layerCount);
        vkEnumerateInstanceLayerProperties(&layerCount, availableLayers.data());

        return std::any_of(availableLayers.begin(), availableLayers.end(),
                           [layerName](const VkLayerProperties& layer)
                           { return strcmp(layer.layerName, layerName) == 0; });
    }

    bool VulkanInstanceImpl::CreateDebugUtilsMessenger(const VkDebugUtilsMessengerCreateInfoEXT& createInfo)
    {
        m_logger.Trace("VulkanInstanceImpl::CreateDebugUtilsMessenger.");

        if (m_context.enableValidationLayers)
        {
            m_context.debugMessenger.create = reinterpret_cast<PFN_vkCreateDebugUtilsMessengerEXT>(
                vkGetInstanceProcAddr(m_context.instance, "vkCreateDebugUtilsMessengerEXT"));
            m_context.debugMessenger.destroy = reinterpret_cast<PFN_vkDestroyDebugUtilsMessengerEXT>(
                vkGetInstanceProcAddr(m_context.instance, "vkDestroyDebugUtilsMessengerEXT"));

            if (m_context.debugMessenger.create == nullptr || m_context.debugMessenger.destroy == nullptr)
            {
                m_logger.Error("Failed to load Vulkan debug-utils messenger functions.");
                Destroy();
                return false;
            }

            VkResult result = m_context.debugMessenger.create(m_context.instance, &createInfo, nullptr,
                                                              &m_context.debugMessenger.messenger);
            if (result != VK_SUCCESS)
            {
                m_logger.Error("Failed to create Vulkan debug-utils messenger.");
                Destroy();
                return false;
            }
            m_logger.Trace("Created Messenger Handle: {}",
                           static_cast<void*>(m_context.debugMessenger.messenger));
        }

        return true;
    }

    void VulkanInstanceImpl::DestroyDebugUtilsMessenger()
    {
        m_logger.Trace("VulkanInstanceImpl::DestroyDebugUtilsMessenger.");

        if (m_context.enableValidationLayers)
        {
            if (m_context.debugMessenger.messenger != VK_NULL_HANDLE &&
                m_context.debugMessenger.destroy != nullptr)
            {
                m_logger.Trace("Destroy Messenger Handle: {}",
                               static_cast<void*>(m_context.debugMessenger.messenger));
                m_context.debugMessenger.destroy(m_context.instance, m_context.debugMessenger.messenger,
                                                 nullptr);
                m_context.debugMessenger.messenger = VK_NULL_HANDLE;
                m_context.debugMessenger.create = nullptr;
                m_context.debugMessenger.destroy = nullptr;
            }
        }
    }

} // namespace bloom::backend::vulkan