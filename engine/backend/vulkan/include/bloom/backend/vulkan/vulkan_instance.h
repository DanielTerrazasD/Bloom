#ifndef VULKAN_INSTANCE_H
#define VULKAN_INSTANCE_H

#include <memory>

#include <bloom/backend/vulkan/vulkan_handle_pool.h>
#include <bloom/backend/vulkan/vulkan_device.h>
#include <bloom/backend/vulkan/vulkan_surface.h>
#include <bloom/core/logger.h>
#include <bloom/rhi/rhi_instance.h>

namespace bloom::backend::vulkan
{

    struct DebugUtilsMessenger
    {
        VkDebugUtilsMessengerEXT messenger = VK_NULL_HANDLE;
        PFN_vkCreateDebugUtilsMessengerEXT create = nullptr;
        PFN_vkDestroyDebugUtilsMessengerEXT destroy = nullptr;
    };

    struct VulkanInstanceContext
    {
        VkInstance instance = VK_NULL_HANDLE;
        DebugUtilsMessenger debugMessenger{};
        bool enableValidationLayers = false;
        bool enablePresentation = false;
    };

    class VulkanInstanceImpl final : public rhi::IInstance
    {
    public:
        VulkanInstanceImpl(core::Logger& logger);
        ~VulkanInstanceImpl() override;

        // Instance
        bool Initialize(const rhi::InstanceDesc& desc) override;
        void Destroy() override;

        // Vulkan Handles
        VkInstance GetHandle() const;
        VkDevice GetDeviceHandle(rhi::DeviceHandle device) const;
        VkSurfaceKHR GetSurfaceHandle(rhi::SurfaceHandle surface) const;

        // Device
        rhi::DeviceHandle CreateDevice() override;
        rhi::IDevice* GetDevice(rhi::DeviceHandle device) override;
        void DestroyDevice(rhi::DeviceHandle device) override;

        // Surface
        rhi::SurfaceHandle CreateSurface() override;
        rhi::ISurface* GetSurface(rhi::SurfaceHandle surface) override;
        void DestroySurface(rhi::SurfaceHandle surface) override;

    private:
        VkApplicationInfo FillApplicationInfo(const rhi::InstanceDesc& desc) const;
        VkInstanceCreateInfo FillInstanceCreateInfo(const VkApplicationInfo& appInfo,
                                                    const PFN_vkDebugUtilsMessengerCallbackEXT callback,
                                                    core::Logger& logger);
        VkDebugUtilsMessengerCreateInfoEXT FillDebugUtilsMessengerCreateInfo(
            PFN_vkDebugUtilsMessengerCallbackEXT callback, core::Logger& logger) const;

        void QuerySupportedLayers();
        void QuerySupportedExtensions();

        void ResolveRequiredLayers();
        void ResolveRequiredExtensions();

        bool RequiredLayersSupported() const;
        bool RequiredExtensionsSupported() const;

        bool SupportsExtension(const char* extensionName) const;
        bool SupportsLayer(const char* layerName) const;
        bool CreateDebugUtilsMessenger();
        void DestroyDebugUtilsMessenger();

        inline static constexpr const char* kValidationLayer[] = {"VK_LAYER_KHRONOS_validation"};

        inline static constexpr const char* kDebugUtilsExtension = VK_EXT_DEBUG_UTILS_EXTENSION_NAME;

        core::Logger& m_logger;
        VulkanInstanceContext m_context;
        std::optional<VkDebugUtilsMessengerCreateInfoEXT> m_debugCreateInfo = std::nullopt;
        HandlePool<std::unique_ptr<VulkanDeviceImpl>, rhi::DeviceHandle> m_devices;
        HandlePool<std::unique_ptr<VulkanSurfaceImpl>, rhi::SurfaceHandle> m_surfaces;

        std::vector<VkLayerProperties> m_supportedLayers;
        std::vector<VkExtensionProperties> m_supportedExtensions;
        std::vector<const char*> m_requiredLayers;
        std::vector<const char*> m_requiredExtensions;
    };

} // namespace bloom::backend::vulkan

#endif // VULKAN_INSTANCE_H