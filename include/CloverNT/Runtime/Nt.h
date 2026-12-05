#ifndef CLOVERNT_RUNTIME_NT_H
#define CLOVERNT_RUNTIME_NT_H

#include <CloverNT/Runtime/Kernel.h>

#include <stddef.h>
#include <stdint.h>

#if defined(__cplusplus)
extern "C" {
#endif

typedef void(CloverNT_KERNEL_CALL* CloverPacketSink)(const uint8_t* data, size_t length, void* user);

CloverNT_KERNEL_API CloverBool CloverNT_KERNEL_CALL CloverPacketReady();

CloverNT_KERNEL_API CloverBool CloverNT_KERNEL_CALL CloverPacketSend(
        const char* command, size_t commandLength, const uint8_t* body, size_t bodyLength, uint32_t* outSequence);

CloverNT_KERNEL_API CloverBool CloverNT_KERNEL_CALL CloverPacketCall(const char*      command,
                                                                     size_t           commandLength,
                                                                     const uint8_t*   body,
                                                                     size_t           bodyLength,
                                                                     uint32_t         timeoutMs,
                                                                     CloverPacketSink sink,
                                                                     void*            user);

CloverNT_KERNEL_API CloverBool CloverNT_KERNEL_CALL CloverPacketReceiveByCommand(
        const char* command, size_t commandLength, uint32_t timeoutMs, CloverPacketSink sink, void* user);

CloverNT_KERNEL_API CloverBool CloverNT_KERNEL_CALL CloverPacketReceiveBySequence(uint32_t         sequence,
                                                                                  uint32_t         timeoutMs,
                                                                                  CloverPacketSink sink,
                                                                                  void*            user);

CloverNT_KERNEL_API CloverBool CloverNT_KERNEL_CALL CloverPacketCredential(CloverPacketSink sink, void* user);

#define CLOVER_FAMILY_PACKET 0x00000001u
#define CLOVER_FAMILY_CREDENTIAL 0x00000002u
#define CLOVER_FAMILY_PATCHGUARD 0x00000004u
#define CLOVER_FAMILY_ALL 0x00000007u

#define CLOVER_PATCHGUARD_NEXT 0x00000008u
#define CLOVER_PATCHGUARD_ACTIVE 0x00000001u
#define CLOVER_PATCHGUARD_ENABLED 0x00000002u
#define CLOVER_PATCHGUARD_STATE(lockedMask) (((uint32_t) (lockedMask) >> 2) & 0x3u)

CloverNT_KERNEL_API uint32_t CloverNT_KERNEL_CALL CloverGetLocked();

#if defined(__cplusplus)
} /* extern "C" */
#endif

#endif /* CLOVERNT_RUNTIME_NT_H */
