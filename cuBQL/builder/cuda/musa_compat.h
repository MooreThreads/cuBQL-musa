// SPDX-License-Identifier: Apache-2.0

#pragma once

/*
 * cuBQL's GPU builder deliberately keeps the CUDA spelling of the runtime
 * API.  MCC exposes the same execution model with the musa_* API instead;
 * keep this mapping local to the MUSA compiler path so CUDA and HIP builds
 * retain their existing names and semantics.
 */
#if defined(__MUSACC__)
#  include <musa_runtime.h>

using cudaError_t   = musaError_t;
using cudaStream_t  = musaStream_t;
using cudaEvent_t   = musaEvent_t;
using cudaMemPool_t = musaMemPool_t;

#  define cudaSuccess                      musaSuccess
#  define cudaMemcpyDeviceToHost           musaMemcpyDeviceToHost
#  define cudaMemcpyHostToDevice           musaMemcpyHostToDevice
#  define cudaMemcpyDeviceToDevice         musaMemcpyDeviceToDevice
#  define cudaMemcpyDefault                musaMemcpyDefault
#  define cudaMemPoolAttrReleaseThreshold  musaMemPoolAttrReleaseThreshold
#  define cudaGetErrorString               musaGetErrorString
#  define cudaGetLastError                 musaGetLastError
#  define cudaDeviceSynchronize            musaDeviceSynchronize
#  define cudaStreamSynchronize            musaStreamSynchronize
#  define cudaGetDevice                    musaGetDevice
#  define cudaSetDevice                    musaSetDevice
#  define cudaGetDeviceCount               musaGetDeviceCount
#  define cudaMalloc                       musaMalloc
static inline musaError_t cuBQL_musaMallocHost(void **ptr, size_t size)
{
  return musaHostAlloc(ptr, size, musaHostAllocDefault);
}
#  define cudaMallocHost                   cuBQL_musaMallocHost
#  define cudaFree                         musaFree
#  define cudaFreeHost                     musaFreeHost
#  define cudaMallocManaged                musaMallocManaged
#  define cudaMallocAsync                  musaMallocAsync
#  define cudaFreeAsync                    musaFreeAsync
#  define cudaMemcpy                       musaMemcpy
#  define cudaMemcpyAsync                  musaMemcpyAsync
#  define cudaMemcpyFromSymbol             musaMemcpyFromSymbol
#  define cudaMemcpyToSymbol               musaMemcpyToSymbol
#  define cudaMemset                       musaMemset
#  define cudaMemsetAsync                  musaMemsetAsync
#  define cudaDeviceGetDefaultMemPool      musaDeviceGetDefaultMemPool
#  define cudaMemPoolSetAttribute          musaMemPoolSetAttribute
#  define cudaEventCreate                  musaEventCreate
#  define cudaEventDestroy                 musaEventDestroy
#  define cudaEventRecord                  musaEventRecord
#  define cudaEventSynchronize             musaEventSynchronize
#  define cudaEventElapsedTime             musaEventElapsedTime

#endif
