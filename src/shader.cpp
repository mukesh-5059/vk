#include "core.hpp"
#include "utils.hpp"
#include <cstdint>
#include <shaderc/env.h>
#include <shaderc/shaderc.h>
#include <shaderc/shaderc.hpp>
#include <shaderc/status.h>
#include <string>
#include <vulkan/vulkan_core.h>

void Core::destroyShaderModule(VkShaderModule& shader){
    vkDestroyShaderModule(m_logicalDevice, shader, NULL);
}

VkShaderModule Core::createShaderModule(std::string filename, shaderc_shader_kind shaderKind){
    std::string path = "src/shaders/" + filename;
    std::string src = readTextFile(path);
    shaderc::Compiler compiler;
    shaderc::CompileOptions opts;
    opts.SetTargetEnvironment(shaderc_target_env_vulkan, shaderc_env_version_vulkan_1_4);
    opts.SetTargetSpirv(shaderc_spirv_version_1_6);
    opts.SetOptimizationLevel(shaderc_optimization_level_performance);
    shaderc::CompilationResult result = compiler.CompileGlslToSpv(src, shaderKind, filename.c_str(), opts);
    if(result.GetCompilationStatus() != shaderc_compilation_status_success){
        LOG_ERR("SHADER", "Compilation fked up: %s", result.GetErrorMessage().c_str());
        exit(1);
    }
    uint32_t size = (result.cend() - result.cbegin()) * sizeof(uint32_t);
    VkShaderModuleCreateInfo createShaderInfo{
        .sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO,
        .pNext = NULL,
        .flags = 0,
        .codeSize = size,
        .pCode = result.cbegin()
    };
    VkShaderModule shaderModule;
    VkResult res = vkCreateShaderModule(m_logicalDevice, &createShaderInfo, NULL, &shaderModule);
    VK_CHECK_RESULT(res, "create shader module")

    LOG_INFO("SHADER", "%s shader compiled successfully", filename.c_str());
    return shaderModule;
}
