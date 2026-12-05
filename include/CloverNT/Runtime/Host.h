#ifndef CLOVERNT_RUNTIME_HOST_H
#define CLOVERNT_RUNTIME_HOST_H

#include <CloverNT/Runtime/Kernel.h>

#include <stddef.h>
#include <stdint.h>

#if defined(__cplusplus)
extern "C" {
#endif

typedef enum CloverHostMode {
    CLOVER_HOST_MODE_DESKTOP  = 0,
    CLOVER_HOST_MODE_HEADLESS = 1,
} CloverHostMode;

typedef enum CloverHostCapability {
    CLOVER_HOST_CAP_UI          = 1u << 0, /* Electron BrowserWindow / WebContents / NativeImage */
    CLOVER_HOST_CAP_VIRTUAL_ENV = 1u << 1, /* Headless VirtualEnv isolation active               */
    CLOVER_HOST_CAP_API_GUARD   = 1u << 2, /* Desktop interactive ApiGuard / PatchGuard active   */
    CLOVER_HOST_CAP_PACKET_API  = 1u << 3, /* Raw SSO / O3 packet engine available               */
} CloverHostCapability;

CloverNT_KERNEL_API CloverHostMode CloverNT_KERNEL_CALL CloverHostGetMode();
CloverNT_KERNEL_API uint32_t CloverNT_KERNEL_CALL       CloverHostGetCapabilities();

CloverNT_KERNEL_API const char* CloverNT_KERNEL_CALL CloverHostGetPhase();
CloverNT_KERNEL_API void CloverNT_KERNEL_CALL        CloverHostSetPhase(const char* phase);

CloverNT_KERNEL_API const char* CloverNT_KERNEL_CALL CloverHostGetBuildId();
CloverNT_KERNEL_API const char* CloverNT_KERNEL_CALL CloverHostGetAppId();
CloverNT_KERNEL_API const char* CloverNT_KERNEL_CALL CloverHostGetQua();
CloverNT_KERNEL_API const char* CloverNT_KERNEL_CALL CloverHostGetConfigDirectory();
CloverNT_KERNEL_API const char* CloverNT_KERNEL_CALL CloverHostGetDataDirectory();
CloverNT_KERNEL_API const char* CloverNT_KERNEL_CALL CloverHostGetLogsDirectory();
CloverNT_KERNEL_API const char* CloverNT_KERNEL_CALL CloverHostGetAppDirectory();
CloverNT_KERNEL_API const char* CloverNT_KERNEL_CALL CloverHostGetNodeVersion();
CloverNT_KERNEL_API const char* CloverNT_KERNEL_CALL CloverHostGetUvVersion();
CloverNT_KERNEL_API CloverBool CloverNT_KERNEL_CALL  CloverHostGetEventLogEnabled();

typedef struct CloverHeadlessConfigSnapshot {
    const char* qqVersion;
    const char* buildId;
    const char* appId;
    const char* qua;
    const char* appDir;
    const char* wrapperPath;
    const char* configDir;
    const char* dataDir;
    const char* logsDir;
    const char* pluginsDir;
    CloverBool  fetchQrCode;
    CloverBool  exitOnWaiting;

    const char* uin;
    const char* password;
    CloverBool  quickLogin;
    CloverBool  autoLogin;
    CloverBool  qrcodeFallback;
    CloverBool  exitOnKicked;
    uint32_t    loginDelay;

    CloverBool  envEnabled;
    const char* hostName;
    const char* userName;
    const char* machineGuid;
    const char* osRelease;
    const char* osVersion;
    const char* cpuName;
    uint32_t    localeId;
    const char* tempDir;
    const char* userProfileDir;
} CloverHeadlessConfigSnapshot;

CloverNT_KERNEL_API CloverBool CloverNT_KERNEL_CALL
CloverHostGetHeadlessConfig(CloverHeadlessConfigSnapshot* outSnapshot);

typedef struct CloverBackendManifestSnapshot {
    const char* version;
    const char* buildId;
    const char* appId;
    const char* qua;
    const char* platform;
    const char* arch;
    const char* wrapperFile;
    const char* wrapperSha256;
    uint32_t    builtinScriptCount;
    CloverBool  hasAmgomPayload;
} CloverBackendManifestSnapshot;

CloverNT_KERNEL_API CloverBool CloverNT_KERNEL_CALL
CloverHostGetBackendManifest(CloverBackendManifestSnapshot* outSnapshot);

typedef struct CloverWrapperMetadataSnapshot {
    CloverBool  loaded;
    CloverBool  bound;
    CloverBool  registered;
    int32_t     nmVersion;
    uint32_t    nmFlags;
    const char* nmModname;
    const char* nmFilename;
    const char* wrapperPath;
    const char* appDir;
    const char* qqVersion;
    const char* buildId;
    uint64_t    baseAddress;
    uint64_t    imageSize;
} CloverWrapperMetadataSnapshot;

CloverNT_KERNEL_API void CloverNT_KERNEL_CALL CloverHostGetWrapperMetadata(CloverWrapperMetadataSnapshot* outSnapshot);
CloverNT_KERNEL_API void CloverNT_KERNEL_CALL CloverHostSetWrapperBound(CloverBool bound);
CloverNT_KERNEL_API CloverBool CloverNT_KERNEL_CALL CloverHostLoadWrapper(const char* wrapperPathOverride,
                                                                          char*       errorBuf,
                                                                          size_t      errorBufSize);

typedef void(CloverNT_KERNEL_CALL* CloverWrapperCompanionCallback)(
        const char* name, const char* path, uint64_t baseAddress, uint64_t imageSize, void* user);
typedef void(CloverNT_KERNEL_CALL* CloverStringItemCallback)(const char* value, void* user);

CloverNT_KERNEL_API size_t CloverNT_KERNEL_CALL     CloverHostEnumWrapperCompanions(CloverWrapperCompanionCallback cb,
                                                                                    void*                          user);
CloverNT_KERNEL_API CloverBool CloverNT_KERNEL_CALL CloverHostEnumWrapperExports(CloverStringItemCallback cb,
                                                                                 void*                    user);
CloverNT_KERNEL_API void* CloverNT_KERNEL_CALL      CloverHostFindWrapperSymbol(const char* symbolName);

typedef struct CloverHeadlessRunOptions {
    const char*        wrapperPath;     /* UTF-8; null/empty = config/default */
    const char*        configDir;       /* UTF-8; null/empty = config/default */
    const char*        dataDir;         /* UTF-8; null/empty = config/default */
    const char*        pluginsDir;      /* UTF-8; null/empty = config/default */
    const char*        entryScriptPath; /* UTF-8; null/empty = native C++ boot */
    const char*        logLevel;        /* UTF-8; null/empty = config/default */
    const char*        logFile;         /* UTF-8; null/empty = config/default */
    const char*        uin;             /* UTF-8; null/empty = config/default */
    const char*        password;        /* UTF-8; null/empty = config/default */
    const char* const* nodeFlags;       /* extra V8/Node CLI flags            */
    size_t             nodeFlagCount;
    const char* const* envPairs; /* KEY=VALUE pairs                    */
    size_t             envPairCount;
    const char* const* scriptArgs; /* positional args forwarded after -- */
    size_t             scriptArgCount;
    int32_t            noQrCode;          /* non-zero = skip auto QR fetch      */
    int32_t            exitOnWaiting;     /* non-zero = exit 0 once login-ready */
    int32_t            hasLoginDelay;     /* non-zero = override login_delay    */
    uint32_t           loginDelaySeconds; /* seconds before auto-login          */
} CloverHeadlessRunOptions;

CloverNT_KERNEL_API int CloverNT_KERNEL_CALL     CloverHeadlessRun(const CloverHeadlessRunOptions* options);
CloverNT_KERNEL_API int32_t CloverNT_KERNEL_CALL CloverHeadlessVerifyLoad(const char* wrapperPath,
                                                                          const char* logLevel);

CloverNT_KERNEL_API void CloverNT_KERNEL_CALL CloverHostSetVirtualWindowBounds(int32_t x,
                                                                               int32_t y,
                                                                               int32_t width,
                                                                               int32_t height);
CloverNT_KERNEL_API void CloverNT_KERNEL_CALL CloverHostSetVirtualCursorPos(int32_t screenX, int32_t screenY);

#if defined(__cplusplus)
} /* extern "C" */
#endif

#endif /* CLOVERNT_RUNTIME_HOST_H */
