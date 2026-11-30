/*
 * Copyright 2020 The MathWorks, Inc.
 *
 * File: xcp_platform_custom.h
 *
 * Abstract:
 *  Custom implementation for XCP Platform Abstraction Layer interface
 *  supporting ArduPilot
 */

#ifndef XCP_PLATFORM_CUSTOM_H
#define XCP_PLATFORM_CUSTOM_H

#include <stdio.h>
#include <string.h>
#include <stdint.h>

#if defined(AP_HOST_TARGET)
	#include <pthread.h>
#else
	#include "ch.h"
#endif

/* The default "printf-like" logging function is the standard printf */
#define XCP_PRINTF printf

#define PRAGMA(n)   _Pragma(#n)
#define XCP_PRAGMA_PACK_BEGIN(n)     PRAGMA(pack(push, n))
#define XCP_PRAGMA_PACK_END()        PRAGMA(pack(pop))
#define XCP_ATTRIBUTE_ALIGNED(n)
#define XCP_ATTRIBUTE_PACKED
#if defined(AP_HOST_TARGET)
#define XCP_MUTEX_DEFINE(lock) pthread_mutex_t lock
#define XCP_MUTEX_INIT(lock) pthread_mutex_init(&(lock), NULL)
#define XCP_MUTEX_LOCK(lock) pthread_mutex_lock(&(lock))
#define XCP_MUTEX_UNLOCK(lock) pthread_mutex_unlock(&(lock))
#else
/* Define Mutual exclusion APIs */
#define XCP_MUTEX_DEFINE(lock)  mutex_t lock
#define XCP_MUTEX_INIT(lock)    chMtxObjectInit(&lock)
#define XCP_MUTEX_LOCK(lock)    chMtxLock(&lock)
#define XCP_MUTEX_UNLOCK(lock)  chMtxUnlock(&lock)
#endif

#ifdef __cplusplus

extern "C" {

#endif /*__cplusplus*/

/* Define the API to convert the XCP address and extension into the corresponding
   variable address in the target address space */
extern uint8_T* xcpAddressGet(uint8_T addressExtension, uint32_T address);
#define XCP_ADDRESS_GET(addressExtension, address) xcpAddressGet(addressExtension, address)


#ifndef XCP_TIMESTAMP_BASED_ON_SIMULATION_TIME

/* Define the API to get the current timestamp */
extern uint32_T xcpGetTimestamp(void);
#define XCP_TIMESTAMP_GET xcpGetTimestamp

#endif

/* Define the API to pause the execution (sleep) for a specific amount of time */
extern void xcpSleep(uint32_T seconds, uint32_T microseconds);
#define XCP_SLEEP(seconds, microseconds) xcpSleep(seconds, microseconds)

#ifdef __cplusplus
}
#endif /*__cplusplus*/

#endif /* XCP_PLATFORM_CUSTOM_H */
