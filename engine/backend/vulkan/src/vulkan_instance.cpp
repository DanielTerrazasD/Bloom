#include <bloom/backend/vulkan/vulkan_instance.h>

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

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

        if (m_context.instance != VK_NULL_HANDLE)
        {
            m_logger.Warn("Vulkan Instance already initialized.");
            return true;
        }

        // Initialize Vulkan Instance Context.
        m_context.enableValidationLayers = desc.enableValidationLayers;
        m_context.enablePresentation = desc.enablePresentation;

        QuerySupportedLayers();
        QuerySupportedExtensions();

        ResolveRequiredLayers();
        ResolveRequiredExtensions();

        if (!RequiredLayersSupported())
        {
            m_logger.Error("Required Vulkan layers are not supported.");
            return false;
        }

        if (!RequiredExtensionsSupported())
        {
            m_logger.Error("Required Vulkan extensions are not supported.");
            return false;
        }

        VkApplicationInfo appInfo = FillApplicationInfo(desc);
        VkInstanceCreateInfo createInfo = FillInstanceCreateInfo(appInfo, DebugCallback, m_logger);

        VK_CHECK(vkCreateInstance(&createInfo, nullptr, &m_context.instance));
        m_logger.Trace("Created Vulkan Instance: {}", static_cast<void*>(GetHandle()));

        if (!CreateDebugUtilsMessenger())
            return false;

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

    VkDevice VulkanInstanceImpl::GetDeviceHandle(rhi::DeviceHandle device) const
    {
        auto deviceImpl = m_devices.Get(device);
        if (deviceImpl)
            return deviceImpl->get()->GetDeviceHandle();

        return VK_NULL_HANDLE;
    }

    VkSurfaceKHR VulkanInstanceImpl::GetSurfaceHandle(rhi::SurfaceHandle surface) const
    {
        auto surfaceImpl = m_surfaces.Get(surface);
        if (surfaceImpl)
            return surfaceImpl->get()->GetHandle();

        return VK_NULL_HANDLE;
    }

    rhi::DeviceHandle VulkanInstanceImpl::CreateDevice()
    {
        m_logger.Trace("VulkanInstanceImpl::CreateDevice");
        if (m_context.instance == VK_NULL_HANDLE)
        {
            m_logger.Error("Cannot create device: Vulkan Instance is not initialized.");
            return rhi::DeviceHandle{};
        }
        return m_devices.Add(std::make_unique<VulkanDeviceImpl>(m_logger, *this));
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
        if (m_context.instance == VK_NULL_HANDLE)
        {
            m_logger.Error("Cannot create surface: Vulkan Instance is not initialized.");
            return rhi::SurfaceHandle{};
        }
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

    VkApplicationInfo VulkanInstanceImpl::FillApplicationInfo(const rhi::InstanceDesc& desc) const
    {
        VkApplicationInfo appInfo{};
        appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
        appInfo.pApplicationName = desc.applicationName;
        appInfo.applicationVersion = desc.applicationVersion;
        appInfo.pEngineName = desc.engineName;
        appInfo.engineVersion = desc.engineVersion;
        appInfo.apiVersion = VK_API_VERSION_1_4;
        return appInfo;
    }

    VkInstanceCreateInfo VulkanInstanceImpl::FillInstanceCreateInfo(
        const VkApplicationInfo& appInfo, const PFN_vkDebugUtilsMessengerCallbackEXT callback,
        core::Logger& logger)
    {
        if (m_context.enableValidationLayers)
        {
            m_debugCreateInfo = FillDebugUtilsMessengerCreateInfo(callback, logger);
        }

        VkInstanceCreateInfo createInfo{};
        createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
        createInfo.pApplicationInfo = &appInfo;
        createInfo.enabledLayerCount = static_cast<std::uint32_t>(m_requiredLayers.size());
        createInfo.ppEnabledLayerNames = m_requiredLayers.data();
        createInfo.enabledExtensionCount = static_cast<std::uint32_t>(m_requiredExtensions.size());
        createInfo.ppEnabledExtensionNames = m_requiredExtensions.data();
        createInfo.pNext = m_debugCreateInfo.has_value() ? &m_debugCreateInfo.value() : nullptr;
        return createInfo;
    }

    VkDebugUtilsMessengerCreateInfoEXT VulkanInstanceImpl::FillDebugUtilsMessengerCreateInfo(
        PFN_vkDebugUtilsMessengerCallbackEXT callback, core::Logger& logger) const
    {
        VkDebugUtilsMessengerCreateInfoEXT createInfo{};
        createInfo.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT;
        createInfo.messageSeverity =
            VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT;
        // VK_DEBUG_UTILS_MESSAGE_SEVERITY_INFO_BIT_EXT
        // VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT
        createInfo.messageType = VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT |
                                 VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT |
                                 VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT;
        createInfo.pfnUserCallback = callback;
        createInfo.pUserData = &logger;
        return createInfo;
    }

    void VulkanInstanceImpl::QuerySupportedLayers()
    {
        std::uint32_t layerCount;
        vkEnumerateInstanceLayerProperties(&layerCount, nullptr);
        m_supportedLayers.resize(layerCount);
        vkEnumerateInstanceLayerProperties(&layerCount, m_supportedLayers.data());
    }

    void VulkanInstanceImpl::QuerySupportedExtensions()
    {
        std::uint32_t extensionCount;
        vkEnumerateInstanceExtensionProperties(nullptr, &extensionCount, nullptr);
        m_supportedExtensions.resize(extensionCount);
        vkEnumerateInstanceExtensionProperties(nullptr, &extensionCount, m_supportedExtensions.data());
    }

    void VulkanInstanceImpl::ResolveRequiredLayers()
    {
        m_requiredLayers.clear();

        if (m_context.enableValidationLayers)
        {
            m_requiredLayers.push_back("VK_LAYER_KHRONOS_validation");
        }
    }

    void VulkanInstanceImpl::ResolveRequiredExtensions()
    {
        m_requiredExtensions.clear();

        if (m_context.enableValidationLayers)
            m_requiredExtensions.push_back(VK_EXT_DEBUG_UTILS_EXTENSION_NAME);

        if (m_context.enablePresentation)
        {
            // GLFW Extensions (valid until glfwTerminate).
            std::uint32_t glfwExtensionCount = 0;
            const char** glfwExtensions = glfwGetRequiredInstanceExtensions(&glfwExtensionCount);
            if (glfwExtensions == nullptr)
                m_logger.Error("glfwGetRequiredInstanceExtensions failed: GLFW is not initialized "
                               "or Vulkan is not supported.");
            else
                m_requiredExtensions.insert(m_requiredExtensions.end(), glfwExtensions,
                                            glfwExtensions + glfwExtensionCount);
        }
    }

    bool VulkanInstanceImpl::RequiredLayersSupported() const
    {
        return std::all_of(m_requiredLayers.begin(), m_requiredLayers.end(),
                           [this](const char* layerName) { return SupportsLayer(layerName); });
    }

    bool VulkanInstanceImpl::RequiredExtensionsSupported() const
    {
        return std::all_of(m_requiredExtensions.begin(), m_requiredExtensions.end(),
                           [this](const char* extensionName) { return SupportsExtension(extensionName); });
    }

    bool VulkanInstanceImpl::SupportsExtension(const char* extensionName) const
    {
        return std::any_of(m_supportedExtensions.begin(), m_supportedExtensions.end(),
                           [extensionName](const VkExtensionProperties& extension)
                           { return strcmp(extension.extensionName, extensionName) == 0; });
    }

    bool VulkanInstanceImpl::SupportsLayer(const char* layerName) const
    {
        return std::any_of(m_supportedLayers.begin(), m_supportedLayers.end(),
                           [layerName](const VkLayerProperties& layer)
                           { return strcmp(layer.layerName, layerName) == 0; });
    }

    bool VulkanInstanceImpl::CreateDebugUtilsMessenger()
    {
        if (!m_debugCreateInfo.has_value())
            return true;

        const VkDebugUtilsMessengerCreateInfoEXT& createInfo = m_debugCreateInfo.value();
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