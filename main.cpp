#include <cstdint>
#include <iostream>
#include <vector>

#include <vulkan/vulkan.h>

int main() {
    // The loader answers this one itself; no instance or driver call needed.
    uint32_t version = 0;
    VkResult result = vkEnumerateInstanceVersion(&version);
    if (result != VK_SUCCESS) {
        std::cerr << "vkEnumerateInstanceVersion failed: " << result << '\n';
        return 1;
    }

    std::cout << "Vulkan loader version: "
              << VK_API_VERSION_MAJOR(version) << '.'
              << VK_API_VERSION_MINOR(version) << '.'
              << VK_API_VERSION_PATCH(version) << '\n';

    // Instance extensions: call once for the count, once to fill.
    uint32_t extensionCount = 0;
    vkEnumerateInstanceExtensionProperties(nullptr, &extensionCount, nullptr);
    std::vector<VkExtensionProperties> extensions(extensionCount);
    vkEnumerateInstanceExtensionProperties(nullptr, &extensionCount, extensions.data());

    std::cout << "\nInstance extensions (" << extensionCount << "):\n";
    for (const VkExtensionProperties& ext : extensions) {
        std::cout << "  " << ext.extensionName << '\n';
    }

    // Layers: same pattern.
    uint32_t layerCount = 0;
    vkEnumerateInstanceLayerProperties(&layerCount, nullptr);
    std::vector<VkLayerProperties> layers(layerCount);
    vkEnumerateInstanceLayerProperties(&layerCount, layers.data());

    std::cout << "\nLayers (" << layerCount << "):\n";
    for (const VkLayerProperties& layer : layers) {
        std::cout << "  " << layer.layerName << '\n';
    }

    // Describe the app and which Vulkan version it intends to use.
    VkApplicationInfo appInfo{};
    appInfo.sType              = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    appInfo.pApplicationName   = "Destructible Voxel Engine";
    appInfo.applicationVersion = VK_MAKE_API_VERSION(0, 0, 1, 0);
    appInfo.pEngineName        = "No Engine";
    appInfo.engineVersion      = VK_MAKE_API_VERSION(0, 0, 1, 0);
    appInfo.apiVersion         = VK_API_VERSION_1_3;

    // No extensions or layers yet.
    VkInstanceCreateInfo createInfo{};
    createInfo.sType            = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    createInfo.pApplicationInfo = &appInfo;

    VkInstance instance = VK_NULL_HANDLE;
    result = vkCreateInstance(&createInfo, nullptr, &instance);
    if (result != VK_SUCCESS) {
        std::cerr << "vkCreateInstance failed: " << result << '\n';
        return 1;
    }
    std::cout << "\nInstance created\n";

    vkDestroyInstance(instance, nullptr);
    return 0;
}
