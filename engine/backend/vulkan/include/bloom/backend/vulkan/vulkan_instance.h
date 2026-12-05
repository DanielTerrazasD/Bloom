#ifndef VULKAN_INSTANCE_H
#define VULKAN_INSTANCE_H

#include <memory>

#include <bloom/backend/vulkan/vulkan_context.h>
#include <bloom/backend/vulkan/vulkan_handle_pool.h>
#include <bloom/backend/vulkan/vulkan_device.h>
#include <bloom/backend/vulkan/vulkan_surface.h>
#include <bloom/core/logger.h>
#include <bloom/rhi/rhi_instance.h>

namespace bloom::backend::vulkan
{

    class VulkanInstanceImpl final : public rhi::IInstance
    {
    public:
        VulkanInstanceImpl(core::Logger& logger);
        ~VulkanInstanceImpl() override;

        // Instance
        bool Initialize(const rhi::InstanceDesc& desc) override;
        void Destroy() override;
        VkInstance GetHandle() const;

        // Device
        rhi::DeviceHandle CreateDevice() override;
        rhi::IDevice* GetDevice(rhi::DeviceHandle device) override;
        void DestroyDevice(rhi::DeviceHandle device) override;

        // Surface
        rhi::SurfaceHandle CreateSurface() override;
        rhi::ISurface* GetSurface(rhi::SurfaceHandle surface) override;
        void DestroySurface(rhi::SurfaceHandle surface) override;

    private:
        bool SupportsExtension(const char* extensionName) const;
        bool SupportsLayer(const char* layerName) const;
        bool CreateDebugUtilsMessenger(const VkDebugUtilsMessengerCreateInfoEXT& createInfo);
        void DestroyDebugUtilsMessenger();

        inline static constexpr const char* kValidationLayer[] = {"VK_LAYER_KHRONOS_validation"};

        inline static constexpr const char* kDebugUtilsExtension = VK_EXT_DEBUG_UTILS_EXTENSION_NAME;

        core::Logger& m_logger;
        VulkanInstanceContext m_context;
        HandlePool<std::unique_ptr<VulkanDeviceImpl>, rhi::DeviceHandle> m_devices;
        HandlePool<std::unique_ptr<VulkanSurfaceImpl>, rhi::SurfaceHandle> m_surfaces;
    };

} // namespace bloom::backend::vulkan

#endif // VULKAN_INSTANCE_H