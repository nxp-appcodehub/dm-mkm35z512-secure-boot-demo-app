/*
 * Copyright 2017-2020, 2026 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include <stdint.h>
#include <string.h>

#include "mflash_drv.h"
#include "pin_mux.h"
#include "fsl_flash.h"
#include "fsl_device_registers.h"
#include "fsl_ftfx_cache.h"

/*! @brief Flash driver Structure */
static flash_config_t s_flashDriver;
static ftfx_cache_config_t s_flashSpeculation;

static uint32_t pflashBlockBase;
static uint32_t pflashTotalSize;
static uint32_t pflashSectorSize;
static uint32_t pflashPageSize;

static void speculation_buffer_clear(void)
{
  
  FTFx_CACHE_ClearCachePrefetchSpeculation(&s_flashSpeculation, true);
  
}

/* API - initialize 'mflash' */
int32_t mflash_drv_init(void)
{
    status_t result;

    result = FLASH_Init(&s_flashDriver);
    if (result != kStatus_Success)
    {
        return result;
    }

    result = FLASH_GetProperty(&s_flashDriver, kFLASH_PropertyPflash0BlockBaseAddr, &pflashBlockBase);
    if (result != kStatus_Success)
    {
        return result;
    }

    result = FLASH_GetProperty(&s_flashDriver, kFLASH_PropertyPflash0SectorSize, &pflashSectorSize);
    if (result != kStatus_Success)
    {
        return result;
    }

    result = FLASH_GetProperty(&s_flashDriver, kFLASH_PropertyPflash0TotalSize, &pflashTotalSize);
    if (result != kStatus_Success)
    {
        return result;
    }

    if (pflashSectorSize != MFLASH_SECTOR_SIZE) /*|| (pflashPageSize != MFLASH_PAGE_SIZE))*/
    {
        return kStatus_Fail;
    }

    return kStatus_Success;
}

/* API - Erase single sector */
int32_t mflash_drv_sector_erase(uint32_t sector_addr)
{

    status_t ret;

    if (false == mflash_drv_is_sector_aligned(sector_addr))
    {
        return kStatus_InvalidArgument;
    }
    else
    {
      ret = FLASH_Erase(&s_flashDriver, sector_addr, MFLASH_SECTOR_SIZE, kFLASH_ApiEraseKey);
    }
    
    speculation_buffer_clear();
    
    return ret;

}

/* API - Page program */
int32_t mflash_drv_page_program(uint32_t page_addr, uint32_t *data)
{

  status_t ret;
  
  if (false == mflash_drv_is_page_aligned(page_addr))
  {
    return kStatus_InvalidArgument;
  }
  else
  {
    ret = FLASH_Program(&s_flashDriver, page_addr, (uint8_t *)data, MFLASH_PAGE_SIZE);
  }
  
  speculation_buffer_clear();
  
  return ret;

}

/* API - Phrase program */
int32_t mflash_drv_phrase_program(uint32_t page_addr, uint32_t *data)
{
  status_t ret;
  
  if (false == mflash_drv_is_phrase_aligned(page_addr))
  {
    return kStatus_InvalidArgument;
  }
  else
  {
    ret = FLASH_Program(&s_flashDriver, page_addr, (uint8_t *)data, MFLASH_PHRASE_SIZE);
  }
  
  speculation_buffer_clear();
  
  return ret;
}

/* API - Read data */
int32_t mflash_drv_read(uint32_t addr, uint32_t *buffer, uint32_t len)
{
    (void)memcpy(buffer, (void *)addr, len);
    return kStatus_Success;
}

/* API - Get pointer to FLASH region */
void *mflash_drv_phys2log(uint32_t addr, uint32_t len)
{
    /* FLASH is directly mapped in the address space */
    return (void *)(addr);
}

/* API - Get pointer to FLASH region */
uint32_t mflash_drv_log2phys(void *ptr, uint32_t len)
{
    /* FLASH is directly mapped in the address space */
    return ((uint32_t)ptr);
}
