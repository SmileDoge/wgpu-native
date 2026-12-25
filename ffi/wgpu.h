#ifndef WGPU_H_
#define WGPU_H_

#include "webgpu.h"

typedef enum WGPUNativeSType {
    // Start at 0003 since that's allocated range for wgpu-native
    WGPUSType_DeviceExtras = 0x00030001,
    WGPUSType_NativeLimits = 0x00030002,
    WGPUSType_PipelineLayoutExtras = 0x00030003,
    WGPUSType_ShaderSourceGLSL = 0x00030004,
    WGPUSType_InstanceExtras = 0x00030006,
    WGPUSType_BindGroupEntryExtras = 0x00030007,
    WGPUSType_BindGroupLayoutEntryExtras = 0x00030008,
    WGPUSType_QuerySetDescriptorExtras = 0x00030009,
    WGPUSType_SurfaceConfigurationExtras = 0x0003000A,
    WGPUSType_SurfaceSourceSwapChainPanel = 0x0003000B,
    WGPUSType_PrimitiveStateExtras = 0x0003000C,
    // openRTS's fork: ray queries (wgpuDeviceCreateBlas / Tlas).
    WGPUSType_BindGroupEntryAccelerationStructure = 0x00030100,
    WGPUSType_BindGroupLayoutEntryAccelerationStructure = 0x00030101,
    // openRTS's fork: which of wgpu's own checks a shader module goes without.
    WGPUSType_ShaderModuleChecks = 0x00030102,
    WGPUNativeSType_Force32 = 0x7FFFFFFF
} WGPUNativeSType;

typedef enum WGPUNativeFeature {
    WGPUNativeFeature_PushConstants = 0x00030001,
    WGPUNativeFeature_TextureAdapterSpecificFormatFeatures = 0x00030002,
    WGPUNativeFeature_MultiDrawIndirectCount = 0x00030004,
    WGPUNativeFeature_VertexWritableStorage = 0x00030005,
    WGPUNativeFeature_TextureBindingArray = 0x00030006,
    WGPUNativeFeature_SampledTextureAndStorageBufferArrayNonUniformIndexing = 0x00030007,
    WGPUNativeFeature_PipelineStatisticsQuery = 0x00030008,
    WGPUNativeFeature_StorageResourceBindingArray = 0x00030009,
    WGPUNativeFeature_PartiallyBoundBindingArray = 0x0003000A,
    WGPUNativeFeature_TextureFormat16bitNorm = 0x0003000B,
    WGPUNativeFeature_TextureCompressionAstcHdr = 0x0003000C,
    WGPUNativeFeature_MappablePrimaryBuffers = 0x0003000E,
    WGPUNativeFeature_BufferBindingArray = 0x0003000F,
    WGPUNativeFeature_UniformBufferAndStorageTextureArrayNonUniformIndexing = 0x00030010,
    // TODO: requires wgpu.h api change
    // WGPUNativeFeature_AddressModeClampToZero = 0x00030011,
    // WGPUNativeFeature_AddressModeClampToBorder = 0x00030012,
    WGPUNativeFeature_PolygonModeLine = 0x00030013,
    WGPUNativeFeature_PolygonModePoint = 0x00030014,
    WGPUNativeFeature_ConservativeRasterization = 0x00030015,
    // WGPUNativeFeature_ClearTexture = 0x00030016,
    WGPUNativeFeature_SpirvShaderPassthrough = 0x00030017,
    // WGPUNativeFeature_Multiview = 0x00030018,
    WGPUNativeFeature_VertexAttribute64bit = 0x00030019,
    WGPUNativeFeature_TextureFormatNv12 = 0x0003001A,
    WGPUNativeFeature_RayQuery = 0x0003001C,
    WGPUNativeFeature_ShaderF64 = 0x0003001D,
    WGPUNativeFeature_ShaderI16 = 0x0003001E,
    WGPUNativeFeature_ShaderPrimitiveIndex = 0x0003001F,
    WGPUNativeFeature_ShaderEarlyDepthTest = 0x00030020,
    WGPUNativeFeature_Subgroup = 0x00030021,
    WGPUNativeFeature_SubgroupVertex = 0x00030022,
    WGPUNativeFeature_SubgroupBarrier = 0x00030023,
    WGPUNativeFeature_TimestampQueryInsideEncoders = 0x00030024,
    WGPUNativeFeature_TimestampQueryInsidePasses = 0x00030025,
    WGPUNativeFeature_ShaderInt64 = 0x00030026,
    // openRTS's fork: VK_KHR_external_memory_win32 (wgpuDeviceImportD3D11SharedTexture).
    WGPUNativeFeature_VulkanExternalMemoryWin32 = 0x00030100,
    WGPUNativeFeature_Force32 = 0x7FFFFFFF
} WGPUNativeFeature;

typedef enum WGPULogLevel {
    WGPULogLevel_Off = 0x00000000,
    WGPULogLevel_Error = 0x00000001,
    WGPULogLevel_Warn = 0x00000002,
    WGPULogLevel_Info = 0x00000003,
    WGPULogLevel_Debug = 0x00000004,
    WGPULogLevel_Trace = 0x00000005,
    WGPULogLevel_Force32 = 0x7FFFFFFF
} WGPULogLevel;

typedef WGPUFlags WGPUInstanceBackend;
static const WGPUInstanceBackend WGPUInstanceBackend_All = 0x00000000;
static const WGPUInstanceBackend WGPUInstanceBackend_Vulkan = 1 << 0;
static const WGPUInstanceBackend WGPUInstanceBackend_GL = 1 << 1;
static const WGPUInstanceBackend WGPUInstanceBackend_Metal = 1 << 2;
static const WGPUInstanceBackend WGPUInstanceBackend_DX12 = 1 << 3;
static const WGPUInstanceBackend WGPUInstanceBackend_DX11 = 1 << 4;
static const WGPUInstanceBackend WGPUInstanceBackend_BrowserWebGPU = 1 << 5;
// Vulkan, Metal, DX12 and BrowserWebGPU
static const WGPUInstanceBackend WGPUInstanceBackend_Primary = (1 << 0) | (1 << 2) | (1 << 3) | (1 << 5);
// GL and DX11
static const WGPUInstanceBackend WGPUInstanceBackend_Secondary = (1 << 1) | (1 << 4);
static const WGPUInstanceBackend WGPUInstanceBackend_Force32 = 0x7FFFFFFF;

typedef WGPUFlags WGPUInstanceFlag;
static const WGPUInstanceFlag WGPUInstanceFlag_Default = 0x00000000;
static const WGPUInstanceFlag WGPUInstanceFlag_Debug = 1 << 0;
static const WGPUInstanceFlag WGPUInstanceFlag_Validation = 1 << 1;
static const WGPUInstanceFlag WGPUInstanceFlag_DiscardHalLabels = 1 << 2;
static const WGPUInstanceFlag WGPUInstanceFlag_Force32 = 0x7FFFFFFF;

typedef enum WGPUDx12Compiler {
    WGPUDx12Compiler_Undefined = 0x00000000,
    WGPUDx12Compiler_Fxc = 0x00000001,
    WGPUDx12Compiler_Dxc = 0x00000002,
    WGPUDx12Compiler_Force32 = 0x7FFFFFFF
} WGPUDx12Compiler;

typedef enum WGPUGles3MinorVersion {
    WGPUGles3MinorVersion_Automatic = 0x00000000,
    WGPUGles3MinorVersion_Version0 = 0x00000001,
    WGPUGles3MinorVersion_Version1 = 0x00000002,
    WGPUGles3MinorVersion_Version2 = 0x00000003,
    WGPUGles3MinorVersion_Force32 = 0x7FFFFFFF
} WGPUGles3MinorVersion;

typedef enum WGPUPipelineStatisticName {
    WGPUPipelineStatisticName_VertexShaderInvocations = 0x00000000,
    WGPUPipelineStatisticName_ClipperInvocations = 0x00000001,
    WGPUPipelineStatisticName_ClipperPrimitivesOut = 0x00000002,
    WGPUPipelineStatisticName_FragmentShaderInvocations = 0x00000003,
    WGPUPipelineStatisticName_ComputeShaderInvocations = 0x00000004,
    WGPUPipelineStatisticName_Force32 = 0x7FFFFFFF
} WGPUPipelineStatisticName WGPU_ENUM_ATTRIBUTE;

typedef enum WGPUNativeQueryType {
    WGPUNativeQueryType_PipelineStatistics = 0x00030000,
    WGPUNativeQueryType_Force32 = 0x7FFFFFFF
} WGPUNativeQueryType WGPU_ENUM_ATTRIBUTE;

typedef enum WGPUDxcMaxShaderModel {
    WGPUDxcMaxShaderModel_V6_0 = 0x00000000,
    WGPUDxcMaxShaderModel_V6_1 = 0x00000001,
    WGPUDxcMaxShaderModel_V6_2 = 0x00000002,
    WGPUDxcMaxShaderModel_V6_3 = 0x00000003,
    WGPUDxcMaxShaderModel_V6_4 = 0x00000004,
    WGPUDxcMaxShaderModel_V6_5 = 0x00000005,
    WGPUDxcMaxShaderModel_V6_6 = 0x00000006,
    WGPUDxcMaxShaderModel_V6_7 = 0x00000007,
    WGPUDxcMaxShaderModel_Force32 = 0x7FFFFFFF
} WGPUDxcMaxShaderModel;

typedef enum WGPUGLFenceBehaviour {
    WGPUGLFenceBehaviour_Normal = 0x00000000,
    WGPUGLFenceBehaviour_AutoFinish = 0x00000001,
    WGPUGLFenceBehaviour_Force32 = 0x7FFFFFFF
} WGPUGLFenceBehaviour;

typedef enum WGPUDx12SwapchainKind {
    WGPUDx12SwapchainKind_Undefined = 0x00000000,
    WGPUDx12SwapchainKind_DxgiFromHwnd = 0x00000001,
    WGPUDx12SwapchainKind_DxgiFromVisual = 0x00000002,
    WGPUDx12SwapchainKind_Force32 = 0x7FFFFFFF
} WGPUDx12SwapchainKind;

typedef struct WGPUInstanceExtras {
    WGPUChainedStruct chain;
    WGPUInstanceBackend backends;
    WGPUInstanceFlag flags;
    WGPUDx12Compiler dx12ShaderCompiler;
    WGPUGles3MinorVersion gles3MinorVersion;
    WGPUGLFenceBehaviour glFenceBehaviour;
    WGPUStringView dxcPath;
    WGPUDxcMaxShaderModel dxcMaxShaderModel;
    WGPUDx12SwapchainKind dx12PresentationSystem;

    WGPU_NULLABLE const uint8_t* budgetForDeviceCreation;
    WGPU_NULLABLE const uint8_t* budgetForDeviceLoss;
} WGPUInstanceExtras;

typedef struct WGPUDeviceExtras {
    WGPUChainedStruct chain;
    WGPUStringView tracePath;
} WGPUDeviceExtras;

typedef struct WGPUNativeLimits {
    /** This struct chain is used as mutable in some places and immutable in others. */
    WGPUChainedStructOut chain;
    uint32_t maxPushConstantSize;
    uint32_t maxNonSamplerBindings;
} WGPUNativeLimits;

typedef struct WGPUPushConstantRange {
    WGPUShaderStage stages;
    uint32_t start;
    uint32_t end;
} WGPUPushConstantRange;

typedef struct WGPUPipelineLayoutExtras {
    WGPUChainedStruct chain;
    size_t pushConstantRangeCount;
    WGPUPushConstantRange const * pushConstantRanges;
} WGPUPipelineLayoutExtras;

typedef uint64_t WGPUSubmissionIndex;

typedef struct WGPUShaderDefine {
    WGPUStringView name;
    WGPUStringView value;
} WGPUShaderDefine;

typedef struct WGPUShaderSourceGLSL {
    WGPUChainedStruct chain;
    WGPUShaderStage stage;
    WGPUStringView code;
    uint32_t defineCount;
    WGPUShaderDefine * defines;
} WGPUShaderSourceGLSL;

typedef struct WGPUShaderModuleDescriptorSpirV {
    WGPUStringView label;
    uint32_t sourceSize;
    uint32_t const * source;
} WGPUShaderModuleDescriptorSpirV;

typedef struct WGPURegistryReport {
   size_t numAllocated;
   size_t numKeptFromUser;
   size_t numReleasedFromUser;
   size_t elementSize;
} WGPURegistryReport;

typedef struct WGPUHubReport {
    WGPURegistryReport adapters;
    WGPURegistryReport devices;
    WGPURegistryReport queues;
    WGPURegistryReport pipelineLayouts;
    WGPURegistryReport shaderModules;
    WGPURegistryReport bindGroupLayouts;
    WGPURegistryReport bindGroups;
    WGPURegistryReport commandBuffers;
    WGPURegistryReport renderBundles;
    WGPURegistryReport renderPipelines;
    WGPURegistryReport computePipelines;
    WGPURegistryReport pipelineCaches;
    WGPURegistryReport querySets;
    WGPURegistryReport buffers;
    WGPURegistryReport textures;
    WGPURegistryReport textureViews;
    WGPURegistryReport samplers;
} WGPUHubReport;

typedef struct WGPUGlobalReport {
    WGPURegistryReport surfaces;
    WGPUHubReport hub;
} WGPUGlobalReport;

typedef struct WGPUInstanceEnumerateAdapterOptions {
    WGPUChainedStruct const * nextInChain;
    WGPUInstanceBackend backends;
} WGPUInstanceEnumerateAdapterOptions;

typedef struct WGPUBindGroupEntryExtras {
    WGPUChainedStruct chain;
    WGPUBuffer const * buffers;
    size_t bufferCount;
    WGPUSampler const * samplers;
    size_t samplerCount;
    WGPUTextureView const * textureViews;
    size_t textureViewCount;
} WGPUBindGroupEntryExtras;

typedef struct WGPUBindGroupLayoutEntryExtras {
    WGPUChainedStruct chain;
    uint32_t count;
} WGPUBindGroupLayoutEntryExtras;

typedef struct WGPUQuerySetDescriptorExtras {
    WGPUChainedStruct chain;
    WGPUPipelineStatisticName const * pipelineStatistics;
    size_t pipelineStatisticCount;
} WGPUQuerySetDescriptorExtras WGPU_STRUCTURE_ATTRIBUTE;

typedef struct WGPUSurfaceConfigurationExtras {
    WGPUChainedStruct chain;
    uint32_t desiredMaximumFrameLatency;
} WGPUSurfaceConfigurationExtras WGPU_STRUCTURE_ATTRIBUTE;

/**
* Chained in @ref WGPUSurfaceDescriptor to make a @ref WGPUSurface wrapping a WinUI [`SwapChainPanel`](https://learn.microsoft.com/en-us/windows/windows-app-sdk/api/winrt/microsoft.ui.xaml.controls.swapchainpanel).
*/
typedef struct WGPUSurfaceSourceSwapChainPanel {
    WGPUChainedStruct chain;
    /**
    * A pointer to the [`ISwapChainPanelNative`](https://learn.microsoft.com/en-us/windows/windows-app-sdk/api/win32/microsoft.ui.xaml.media.dxinterop/nn-microsoft-ui-xaml-media-dxinterop-iswapchainpanelnative)
    * interface of the SwapChainPanel that will be wrapped by the @ref WGPUSurface.
    */
    void * panelNative;
} WGPUSurfaceSourceSwapChainPanel WGPU_STRUCTURE_ATTRIBUTE;

typedef enum WGPUPolygonMode {
    WGPUPolygonMode_Fill = 0,
    WGPUPolygonMode_Line = 1,
    WGPUPolygonMode_Point = 2,
} WGPUPolygonMode;

typedef struct WGPUPrimitiveStateExtras {
    WGPUChainedStruct chain;
    WGPUPolygonMode polygonMode;
    WGPUBool conservative;
} WGPUPrimitiveStateExtras WGPU_STRUCTURE_ATTRIBUTE;

typedef void (*WGPULogCallback)(WGPULogLevel level, WGPUStringView message, void * userdata);

typedef enum WGPUNativeTextureFormat {
    // From Features::TEXTURE_FORMAT_16BIT_NORM
    WGPUNativeTextureFormat_R16Unorm = 0x00030001,
    WGPUNativeTextureFormat_R16Snorm = 0x00030002,
    WGPUNativeTextureFormat_Rg16Unorm = 0x00030003,
    WGPUNativeTextureFormat_Rg16Snorm = 0x00030004,
    WGPUNativeTextureFormat_Rgba16Unorm = 0x00030005,
    WGPUNativeTextureFormat_Rgba16Snorm = 0x00030006,
    // From Features::TEXTURE_FORMAT_NV12
    WGPUNativeTextureFormat_NV12 = 0x00030007,
    WGPUNativeTextureFormat_P010 = 0x00030008,
} WGPUNativeTextureFormat;


// openRTS's fork: ray queries (WGPUNativeFeature_RayQuery; wgpu's
// EXPERIMENTAL_RAY_QUERY, Vulkan's VK_KHR_ray_query, D3D12's tier 1.1).
// Bottom-level structures (a model's triangles) and top-level ones (the
// instances), built on a command encoder, bound to shaders that declare
// `enable wgpu_ray_query;` and `var acc: acceleration_structure;`.
// Buffers read by a build need WGPUBufferUsage_BlasInput (vertices,
// indices, transforms).
typedef struct WGPUBlasImpl* WGPUBlas;
typedef struct WGPUTlasImpl* WGPUTlas;

static const uint64_t WGPUBufferUsage_BlasInput = 1ull << 10;
static const uint64_t WGPUBufferUsage_TlasInput = 1ull << 11;

// wgt::AccelerationStructureFlags
typedef enum WGPUAccelerationStructureFlag {
    WGPUAccelerationStructureFlag_AllowUpdate = 1 << 0,
    WGPUAccelerationStructureFlag_AllowCompaction = 1 << 1,
    WGPUAccelerationStructureFlag_PreferFastTrace = 1 << 2,
    WGPUAccelerationStructureFlag_PreferFastBuild = 1 << 3,
    WGPUAccelerationStructureFlag_LowMemory = 1 << 4,
    WGPUAccelerationStructureFlag_UseTransform = 1 << 5,
    WGPUAccelerationStructureFlag_Force32 = 0x7FFFFFFF
} WGPUAccelerationStructureFlag;

// wgt::AccelerationStructureGeometryFlags
typedef enum WGPUAccelerationStructureGeometryFlag {
    WGPUAccelerationStructureGeometryFlag_Opaque = 1 << 0,
    WGPUAccelerationStructureGeometryFlag_NoDuplicateAnyHitInvocation = 1 << 1,
    WGPUAccelerationStructureGeometryFlag_Force32 = 0x7FFFFFFF
} WGPUAccelerationStructureGeometryFlag;

typedef enum WGPUAccelerationStructureUpdateMode {
    WGPUAccelerationStructureUpdateMode_Build = 0,
    WGPUAccelerationStructureUpdateMode_PreferUpdate = 1,
    WGPUAccelerationStructureUpdateMode_Force32 = 0x7FFFFFFF
} WGPUAccelerationStructureUpdateMode;

// One triangle geometry's size (wgt::BlasTriangleGeometrySizeDescriptor);
// indexFormat Undefined: none (indexCount ignored).
typedef struct WGPUBlasTriangleGeometrySize {
    WGPUVertexFormat vertexFormat;
    uint32_t vertexCount;
    WGPUIndexFormat indexFormat;
    uint32_t indexCount;
    uint32_t flags; // WGPUAccelerationStructureGeometryFlag bits
} WGPUBlasTriangleGeometrySize;

typedef struct WGPUBlasDescriptor {
    WGPUStringView label;
    uint32_t flags; // WGPUAccelerationStructureFlag bits
    WGPUAccelerationStructureUpdateMode updateMode;
    size_t geometryCount;
    WGPUBlasTriangleGeometrySize const * geometries;
} WGPUBlasDescriptor;

typedef struct WGPUTlasDescriptor {
    WGPUStringView label;
    uint32_t maxInstances;
    uint32_t flags; // WGPUAccelerationStructureFlag bits
    WGPUAccelerationStructureUpdateMode updateMode;
} WGPUTlasDescriptor;

// A geometry built into a BLAS: its size as created, its buffers.
typedef struct WGPUBlasTriangleGeometry {
    WGPUBlasTriangleGeometrySize size;
    WGPUBuffer vertexBuffer;
    uint32_t firstVertex;
    uint64_t vertexStride;
    WGPUBuffer indexBuffer;     // NULL: none
    uint32_t firstIndex;
    WGPUBuffer transformBuffer; // NULL: none (3x4 row-major floats)
    uint64_t transformBufferOffset;
} WGPUBlasTriangleGeometry;

typedef struct WGPUBlasBuildEntry {
    WGPUBlas blas;
    size_t geometryCount;
    WGPUBlasTriangleGeometry const * geometries;
} WGPUBlasBuildEntry;

// An instance of a TLAS: its BLAS (NULL: an empty slot), a 3x4 row-major
// transform, the shader's custom data (24 bits) and mask.
typedef struct WGPUTlasInstance {
    WGPUBlas blas;
    float transform[12];
    uint32_t customData;
    uint32_t mask;
} WGPUTlasInstance;

typedef struct WGPUTlasBuildEntry {
    WGPUTlas tlas;
    size_t instanceCount;
    WGPUTlasInstance const * instances;
} WGPUTlasBuildEntry;

// Chained on a WGPUBindGroupLayoutEntry: the binding is an acceleration structure.
typedef struct WGPUBindGroupLayoutEntryAccelerationStructure {
    WGPUChainedStruct chain;
    WGPUBool vertexReturn;
} WGPUBindGroupLayoutEntryAccelerationStructure;

// Chained on a WGPUBindGroupEntry: the TLAS bound.
typedef struct WGPUBindGroupEntryAccelerationStructure {
    WGPUChainedStruct chain;
    WGPUTlas tlas;
} WGPUBindGroupEntryAccelerationStructure;

// Chained on a WGPUShaderModuleDescriptor. Not chained, or zero: the module
// keeps every check, as in wgpu-native.
//
// skipLoopBounding: wgpu puts a count of 2^64 turns into every loop, so that
// the driver's compiler never meets one without an end (undefined behaviour:
// it may drop other checks on the strength of it). It costs time in each turn
// and keeps the compiler from unrolling. Only for a shader whose every loop is
// known to end, never for one from outside the program. The checks of buffer
// and array bounds stay.
#define WGPU_OPENRTS_SHADER_MODULE_CHECKS 1
typedef struct WGPUShaderModuleChecks {
    WGPUChainedStruct chain;
    WGPUBool skipLoopBounding;
} WGPUShaderModuleChecks;

#ifdef __cplusplus
extern "C" {
#endif

// openRTS's fork: ray queries (see WGPUBlas above). NULL on an error (the
// device's error callback says why).
WGPUBlas wgpuDeviceCreateBlas(WGPUDevice device, WGPUBlasDescriptor const * descriptor);
WGPUTlas wgpuDeviceCreateTlas(WGPUDevice device, WGPUTlasDescriptor const * descriptor);
void wgpuBlasRelease(WGPUBlas blas);
void wgpuTlasRelease(WGPUTlas tlas);
void wgpuCommandEncoderBuildAccelerationStructures(WGPUCommandEncoder commandEncoder, size_t blasCount, WGPUBlasBuildEntry const * blas,
                                                   size_t tlasCount, WGPUTlasBuildEntry const * tlas);

// openRTS's fork: opacity micromaps (VK_EXT_opacity_micromap, D3D12's DXR
// 1.2) for one BLAS geometry each: `micromapCount` 4-state micromaps of
// 4^subdivisionLevel micro-triangles (2 bits each, the bird-curve order,
// ((4^level * 2 + 7) / 8) bytes each) in `data`, and per triangle of the
// geometry (its index order) a micromap or a special index: -1 transparent,
// -2 opaque, -3 unknown transparent, -4 unknown opaque. Unknown ones go to
// the shader's candidates. wgpuDeviceSetNextBlasOpacityMicromaps gives the
// next wgpuDeviceCreateBlas on this thread one a geometry (NULL: none).
typedef struct WGPUOpacityMicromapImpl* WGPUOpacityMicromap;
typedef struct WGPUOpacityMicromapDescriptor {
    uint32_t subdivisionLevel;
    uint32_t micromapCount;
    uint8_t const * data;
    size_t dataSize;
    int32_t const * indices;
    size_t indexCount;
} WGPUOpacityMicromapDescriptor;
WGPUBool wgpuDeviceSupportsOpacityMicromaps(WGPUDevice device);
WGPUOpacityMicromap wgpuDeviceCreateOpacityMicromap(WGPUDevice device, WGPUOpacityMicromapDescriptor const * descriptor);
void wgpuOpacityMicromapRelease(WGPUOpacityMicromap micromap);
void wgpuDeviceSetNextBlasOpacityMicromaps(WGPUDevice device, size_t count, WGPUOpacityMicromap const * micromaps);

void wgpuGenerateReport(WGPUInstance instance, WGPUGlobalReport * report);

// openRTS's fork (Windows): a texture over a D3D11 texture shared by an NT
// handle (D3D11_RESOURCE_MISC_SHARED_NTHANDLE). Vulkan: the device asked for
// WGPUNativeFeature_VulkanExternalMemoryWin32; D3D12: the handle opened by
// the device. NULL when it cannot.
WGPUTexture wgpuDeviceImportD3D11SharedTexture(WGPUDevice device, void * sharedHandle, WGPUTextureDescriptor const * descriptor);
// openRTS's fork (Windows): a fence shared by an NT handle (a D3D11 fence
// made with D3D11_FENCE_FLAG_SHARED) opened by the device: D3D12's
// OpenSharedHandle, or a Vulkan timeline semaphore importing it (the device
// asked for WGPUNativeFeature_VulkanExternalMemoryWin32 gets
// VK_KHR_external_semaphore_win32 when the GPU has it). An opaque pointer,
// NULL when it cannot; released by wgpuDeviceReleaseSharedFence.
void * wgpuDeviceOpenSharedFence(WGPUDevice device, void * sharedHandle);
void wgpuDeviceReleaseSharedFence(void * fence);
// The fence set to `value` on the queue after what was submitted so far, or
// the queue's next work held until the fence reaches it (on the GPU).
WGPUBool wgpuQueueSignalSharedFence(WGPUQueue queue, void * fence, uint64_t value);
WGPUBool wgpuQueueWaitSharedFence(WGPUQueue queue, void * fence, uint64_t value);
// openRTS's fork (Windows, D3D12): a fence shared by an NT handle (a D3D11
// fence made with D3D11_FENCE_FLAG_SHARED) opened by the device, as an
// ID3D12Fence* the caller releases; NULL when it cannot.
void * wgpuDeviceOpenD3D12SharedFence(WGPUDevice device, void * sharedHandle);
// openRTS's fork (D3D12): the fence (ID3D12Fence*) set to `value` on the
// queue after what was submitted so far, or the queue's next work held until
// the fence reaches it. Returns false on another API.
WGPUBool wgpuQueueSignalD3D12Fence(WGPUQueue queue, void * fence, uint64_t value);
WGPUBool wgpuQueueWaitD3D12Fence(WGPUQueue queue, void * fence, uint64_t value);
size_t wgpuInstanceEnumerateAdapters(WGPUInstance instance, WGPU_NULLABLE WGPUInstanceEnumerateAdapterOptions const * options, WGPUAdapter * adapters);

WGPUSubmissionIndex wgpuQueueSubmitForIndex(WGPUQueue queue, size_t commandCount, WGPUCommandBuffer const * commands);
float wgpuQueueGetTimestampPeriod(WGPUQueue queue);

// Returns true if the queue is empty, or false if there are more queue submissions still in flight.
WGPUBool wgpuDevicePoll(WGPUDevice device, WGPUBool wait, WGPU_NULLABLE WGPUSubmissionIndex const * submissionIndex);
WGPUShaderModule wgpuDeviceCreateShaderModuleSpirV(WGPUDevice device, WGPUShaderModuleDescriptorSpirV const * descriptor);

void wgpuSetLogCallback(WGPULogCallback callback, void * userdata);

void wgpuSetLogLevel(WGPULogLevel level);

uint32_t wgpuGetVersion(void);

void wgpuRenderPassEncoderSetPushConstants(WGPURenderPassEncoder encoder, WGPUShaderStage stages, uint32_t offset, uint32_t sizeBytes, void const * data);
void wgpuComputePassEncoderSetPushConstants(WGPUComputePassEncoder encoder, uint32_t offset, uint32_t sizeBytes, void const * data);
void wgpuRenderBundleEncoderSetPushConstants(WGPURenderBundleEncoder encoder, WGPUShaderStage stages, uint32_t offset, uint32_t sizeBytes, void const * data);

void wgpuRenderPassEncoderMultiDrawIndirect(WGPURenderPassEncoder encoder, WGPUBuffer buffer, uint64_t offset, uint32_t count);
void wgpuRenderPassEncoderMultiDrawIndexedIndirect(WGPURenderPassEncoder encoder, WGPUBuffer buffer, uint64_t offset, uint32_t count);

void wgpuRenderPassEncoderMultiDrawIndirectCount(WGPURenderPassEncoder encoder, WGPUBuffer buffer, uint64_t offset, WGPUBuffer count_buffer, uint64_t count_buffer_offset, uint32_t max_count);
void wgpuRenderPassEncoderMultiDrawIndexedIndirectCount(WGPURenderPassEncoder encoder, WGPUBuffer buffer, uint64_t offset, WGPUBuffer count_buffer, uint64_t count_buffer_offset, uint32_t max_count);

void wgpuComputePassEncoderBeginPipelineStatisticsQuery(WGPUComputePassEncoder computePassEncoder, WGPUQuerySet querySet, uint32_t queryIndex);
void wgpuComputePassEncoderEndPipelineStatisticsQuery(WGPUComputePassEncoder computePassEncoder);
void wgpuRenderPassEncoderBeginPipelineStatisticsQuery(WGPURenderPassEncoder renderPassEncoder, WGPUQuerySet querySet, uint32_t queryIndex);
void wgpuRenderPassEncoderEndPipelineStatisticsQuery(WGPURenderPassEncoder renderPassEncoder);

void wgpuComputePassEncoderWriteTimestamp(WGPUComputePassEncoder computePassEncoder, WGPUQuerySet querySet, uint32_t queryIndex);
void wgpuRenderPassEncoderWriteTimestamp(WGPURenderPassEncoder renderPassEncoder, WGPUQuerySet querySet, uint32_t queryIndex);

#ifdef __cplusplus
} // extern "C"
#endif

#endif
