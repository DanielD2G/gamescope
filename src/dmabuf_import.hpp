#pragma once
#include <vulkan/vulkan_core.h>

namespace gamescope
{
inline bool RetryPowerVRLinearQuery( uint32_t vendor, VkFormat format, uint64_t modifier,
    uint32_t planes, VkImageCreateFlags flags, VkResult result )
{
    return vendor == 0x1010 && modifier == 0 && planes == 1 &&
        flags == VK_IMAGE_CREATE_MUTABLE_FORMAT_BIT && result == VK_ERROR_FORMAT_NOT_SUPPORTED &&
        ( format == VK_FORMAT_R8G8B8A8_UNORM || format == VK_FORMAT_B8G8R8A8_UNORM );
}

inline uint32_t DmabufMemoryType( const VkPhysicalDeviceMemoryProperties &memory,
    uint32_t imageBits, uint32_t fdBits, VkMemoryPropertyFlags preferred )
{
    uint32_t fallback = UINT32_MAX;
    const uint32_t compatible = imageBits & fdBits;
    for ( uint32_t i = 0; i < memory.memoryTypeCount; ++i )
    {
        if ( !( compatible & ( 1u << i ) ) ) continue;
        if ( fallback == UINT32_MAX ) fallback = i;
        if ( ( memory.memoryTypes[i].propertyFlags & preferred ) == preferred ) return i;
    }
    // Device-local is a preference for an existing imported buffer. CPU mapping
    // properties are requirements and must never be silently relaxed.
    return preferred == VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT ? fallback : UINT32_MAX;
}
}
