# NXP Application Code Hub
[<img src="https://mcuxpresso.nxp.com/static/icon/nxp-logo-color.svg" width="100"/>](https://www.nxp.com)

## MKM35Z512 secure boot based on MCUboot

The KM35 secure boot process initiates directly from internal flash memory, as the device does not implement a dedicated ROM-based boot stage. The first 48 KB of flash memory 
(0x0000-0xC000) is reserved for the bootloader, which serves as the Root of Trust (RoT). During system startup, the bootloader verifies the integrity and authenticity of the firmware 
image using cryptographic signature validation before transferring control to the application. An MCUboot-based second-stage bootloader manages firmware images stored in primary and 
secondary slots, enabling secure firmware updates. This architecture provides a trusted execution environment while protecting against firmware tampering, unauthorized code execution, 
and device cloning.

# MCUXpresso OTA examples

MCUXpresso SDK provides several examples and software to demonstrate OTA capabilities of NXP devices. The set of examples located in `ota_examples` targets to demonstrate usage of opensource MCUBoot or ROM bootloader in NXP devices.

['Release notes'](CHANGELOG.md)

#### Boards: 
MKM3xx boards
#### Categories: 
Memory
#### Peripherals: 
FLASH
#### Toolchains: 
IAR


## Table of Contents
1. Software
2. MCUboot examples
3. Hardware
4. Setup
5. Results
6. ROM bootloader examples
7. Release Notes

## 1. Software

# MCUboot Components
- mcuboot_opensource - Bootloader application (recommended starting point)
- ota_mcuboot_basic - Basic OTA application using serial communication
- ota_mcuboot_client - OTA client application using TLS-secured network connection
- ota_mcuboot_server - OTA server application for firmware distribution

# Documentation
MCUboot Documentation: https://docs.mcuboot.com/
Release Notes: CHANGELOG.md

## 2. MCUboot examples

[MCUboot](https://docs.mcuboot.com/) is a second stage bootloader. A device typically needs a bootloader to be able to update firmware and verify its validity before executing it. NXP devices already implement a form of bootloader in their ROM code. The ROM bootloader often implements similar features such as code signature validation or mechanisms for firmware updates. If features offered by the ROM bootloader are not sufficient or a user has special requirements, the typical solution is to use a second-stage bootloader. The typical chain of execution is then: ROM bootloader → Second-stage bootloader → Application.

MCUboot is an open source community project that aims to implement necessary features for firmware update. In MCUXpresso SDK it's used together with OTA applications to give an example of a solution for firmware update.

MCUboot examples structure looks like this:
*	`mcuboot_opensource` - bootloader application, __recommended starting point__
*	`ota_mcuboot_basic` - basic OTA application using a serial line to update
*	`ota_mcuboot_client` - client OTA application using a network connection secured by TLS to update
*	`ota_mcuboot_server` - server OTA application using a network connection to update

The `ota_mcuboot_basic` is always supported. 

# Upgrade modes

NXP implements several image handling strategies in ota_examples to cover specific use cases. Each upgrade mode expands in specific MCUboot configuration which can be found in `mcuboot_config.h`. 

Some upgrade modes of MCUBoot support a so-called revert function. An application can test itself during its first boot and mark itself with a confirmation flag. Otherwise, during the next boot, the bootloader invalidates (deletes) the unconfirmed application and boots the previous version.

Table below shows overview of upgrade modes.

| **Upgrade mode** | **slbconfig.h / Kconfig project configuration** | **Revert** | **Note** | 
|---|---|---|---|
| Swap | CONFIG_BOOT_MODE_SWAP | Yes | The mode performs a complex technique that swaps images and allows to revert back to the previous version.<br>It also produces more flash wear and requires that the flash is able to work with incremental writes within erased flash page. |
| Flash remap | CONFIG_BOOT_MODE_FLASH_REMAP | Yes | Image swapping offloaded to HW using flash remapping feature.<br>See ['MCUboot and flash remapping'](_doc/flash_remap_readme.md) |
| Overwrite only | CONFIG_BOOT_MODE_OVERWRITE_ONLY | No | The image in the primary slot is overwritten with the new one in the secondary slot. |
| Encrypted XIP: Overwrite only | CONFIG_BOOT_MODE_ENCRYPTED_XIP_OVERWRITE | No | Uses modified overwrite-only mode to utilize encrypted XIP.<br>The encrypted image (encrypted offline by imgtool) in the secondary slot is re-encrypted to the primary slot with hardware on-the-fly encryption.<br>See ['MCUboot and Encrypted XIP'](_doc/encrypted_xip.md) |
| Encrypted XIP: Flash remap | CONFIG_BOOT_MODE_ENCRYPTED_XIP_REMAP | Yes | (Experimental) Utilize Encrypted XIP with flash remapping feature. See ['MCUboot and Encrypted XIP'](_doc/encrypted_xip.md) |
| Single application slot | CONFIG_BOOT_MODE_SINGLE_APPLICATION_SLOT | No | This mode is suitable for a device with limited flash memory resource as there is no second slot for image staging.<br>The update can be only done manually by blhost/programmer or from bootloader context using MCUboot's ['serial recovery'](_doc/serial_recovery.md) feature. |

## 3. Hardware
- KM35-based custom hardware platform
- Debug/programming interface compatible with IAR toolchain

## 4. Setup
Build, sign, and program the MCUboot bootloader and application images using the provided applications by following the steps in their respective internal README files.

## 5. Results
After reset, the bootloader acts as the Root of Trust and validates the firmware image before execution.

# Expected behavior:

- Device starts from internal flash.
- MCUboot validates firmware authenticity and integrity.
- Valid images are executed.
- OTA-updated images are installed according to the configured upgrade strategy.
- Rollback is performed automatically for supported modes when an image is not confirmed.
- This demonstrates secure boot and secure firmware update capability while protecting against firmware tampering and unauthorized code execution.


## 6. ROM bootloader examples

A ROM bootloader is a first stage bootloader embedded in a NXP device which offers a lightweight OTA solution with minimum memory footprint. If supported, the ROM bootloader (without the second stage MCUboot) can be evaluated in `ota_rom_basic` example.


#### Project Metadata

<!----- Boards ----->
[![Board badge](https://img.shields.io/badge/Board-CUSTOM_BOARD-blue)]()

<!----- Categories ----->
[![Category badge](https://img.shields.io/badge/Category-MEMORY-yellowgreen)](https://mcuxpresso.nxp.com/appcodehub?category=memory)

<!----- Peripherals ----->
[![Peripheral badge](https://img.shields.io/badge/Peripheral-FLASH-yellow)](https://mcuxpresso.nxp.com/appcodehub?peripheral=flash)

<!----- Toolchains ----->
[![Toolchain badge](https://img.shields.io/badge/Toolchain-IAR-orange)](https://mcuxpresso.nxp.com/appcodehub?toolchain=iar)

## 7. Release Notes<a name="step7"></a>
| Version | Description / Update                           | Date                        |
|:-------:|------------------------------------------------|----------------------------:|
| 1.0     | Initial release on Application Code Hub        | August 10<sup>th</sup> 2026 |