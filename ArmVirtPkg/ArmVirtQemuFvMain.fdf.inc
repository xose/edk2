#
#  Copyright (c) 2011-2015, ARM Limited. All rights reserved.
#  Copyright (c) 2014-2016, Linaro Limited. All rights reserved.
#  Copyright (c) 2015 - 2017, Intel Corporation. All rights reserved.
#
#  SPDX-License-Identifier: BSD-2-Clause-Patent
#

################################################################################
#
# FV Section
#
# [FV] section is used to define what components or modules are placed within a flash
# device file.  This section also defines order the components and modules are positioned
# within the image.  The [FV] section consists of define statements, set statements and
# module statements.
#
################################################################################

[FV.FvMain]
FvNameGuid         = 64074afe-340a-4be6-94ba-91b5b4d0f71e
BlockSize          = 0x40
NumBlocks          = 0         # This FV gets compressed so make it just big enough
FvAlignment        = 16        # FV alignment and FV attributes setting.
ERASE_POLARITY     = 1
MEMORY_MAPPED      = TRUE
STICKY_WRITE       = TRUE
LOCK_CAP           = TRUE
LOCK_STATUS        = TRUE
WRITE_DISABLED_CAP = TRUE
WRITE_ENABLED_CAP  = TRUE
WRITE_STATUS       = TRUE
WRITE_LOCK_CAP     = TRUE
WRITE_LOCK_STATUS  = TRUE
READ_DISABLED_CAP  = TRUE
READ_ENABLED_CAP   = TRUE
READ_STATUS        = TRUE
READ_LOCK_CAP      = TRUE
READ_LOCK_STATUS   = TRUE

  INF MdeModulePkg/Core/Dxe/DxeMain.inf
  INF MdeModulePkg/Universal/PCD/Dxe/Pcd.inf
  INF OvmfPkg/Fdt/VirtioFdtDxe/VirtioFdtDxe.inf
  INF EmbeddedPkg/Drivers/FdtClientDxe/FdtClientDxe.inf
!if $(FLASH_BACKED_RUNTIME_VARIABLE) == TRUE
  INF ArmVirtPkg/QemuPlatformDxe/QemuPlatformDxe.inf
!endif
  INF OvmfPkg/Fdt/HighMemDxe/HighMemDxe.inf

  #
  # PI DXE Drivers producing Architectural Protocols (EFI Services)
  #
  INF ArmPkg/Drivers/CpuDxe/CpuDxe.inf
  INF MdeModulePkg/Core/RuntimeDxe/RuntimeDxe.inf
  INF MdeModulePkg/Universal/SecurityStubDxe/SecurityStubDxe.inf
  INF MdeModulePkg/Universal/CapsuleRuntimeDxe/CapsuleRuntimeDxe.inf
!if $(FLASH_BACKED_RUNTIME_VARIABLE) == TRUE
  INF MdeModulePkg/Universal/FaultTolerantWriteDxe/FaultTolerantWriteDxe.inf
!endif
!if $(QEMU_PV_VARS) == TRUE
  INF OvmfPkg/VirtMmCommunicationDxe/VirtMmCommunication.inf
  INF MdeModulePkg/Universal/Variable/RuntimeDxe/VariableSmmRuntimeDxe.inf
!else
  INF MdeModulePkg/Universal/Variable/RuntimeDxe/VariableRuntimeDxe.inf
!endif
!if $(SECURE_BOOT_ENABLE) == TRUE && $(ENABLE_SETUP_UI) == TRUE
  INF SecurityPkg/VariableAuthenticated/SecureBootConfigDxe/SecureBootConfigDxe.inf
!endif
  INF MdeModulePkg/Universal/MonotonicCounterRuntimeDxe/MonotonicCounterRuntimeDxe.inf
  INF MdeModulePkg/Universal/ResetSystemRuntimeDxe/ResetSystemRuntimeDxe.inf
  INF EmbeddedPkg/RealTimeClockRuntimeDxe/RealTimeClockRuntimeDxe.inf
  INF MdeModulePkg/Universal/Metronome/Metronome.inf
  INF MdeModulePkg/Universal/HiiDatabaseDxe/HiiDatabaseDxe.inf

  #
  # Multiple Console IO support
  #
  INF MdeModulePkg/Universal/Console/ConPlatformDxe/ConPlatformDxe.inf
  INF MdeModulePkg/Universal/Console/ConSplitterDxe/ConSplitterDxe.inf
!if $(ENABLE_VIDEO) == TRUE
  INF MdeModulePkg/Universal/Console/GraphicsConsoleDxe/GraphicsConsoleDxe.inf
!endif
  INF MdeModulePkg/Universal/Console/TerminalDxe/TerminalDxe.inf
  INF MdeModulePkg/Universal/SerialDxe/SerialDxe.inf

  INF ArmVirtPkg/Library/ArmVirtGicPlatformDxe/ArmVirtGicPlatformDxe.inf
!if $(ENABLE_GIC_V2) == TRUE
  INF ArmPkg/Drivers/ArmGicDxe/ArmGicV2Dxe.inf
!endif
  INF ArmPkg/Drivers/ArmGicDxe/ArmGicDxe.inf
  INF ArmPkg/Drivers/TimerDxe/TimerDxe.inf
!if $(FLASH_BACKED_RUNTIME_VARIABLE) == TRUE
  INF OvmfPkg/VirtNorFlashDxe/VirtNorFlashDxe.inf
!endif
  INF MdeModulePkg/Universal/WatchdogTimerDxe/WatchdogTimer.inf
!if $(ENABLE_TIMESTAMP) == TRUE
  INF MdeModulePkg/Universal/TimestampDxe/TimestampDxe.inf
!endif
!if $(ENABLE_RNG) == TRUE
  INF SecurityPkg/RandomNumberGenerator/RngDxe/RngDxe.inf
!endif

  #
  # MP Services
  #
!if $(MP_SERVICES_ENABLE) == TRUE
  INF ArmPkg/Drivers/ArmPsciMpServicesDxe/ArmPsciMpServicesDxe.inf
!endif

  #
  # FAT filesystem + GPT/MBR partitioning + UDF filesystem + virtio-fs
  #
  INF MdeModulePkg/Universal/Disk/DiskIoDxe/DiskIoDxe.inf
  INF MdeModulePkg/Universal/Disk/PartitionDxe/PartitionDxe.inf
  INF FatPkg/EnhancedFatDxe/Fat.inf
  INF MdeModulePkg/Universal/Disk/UnicodeCollation/EnglishDxe/EnglishDxe.inf
!if $(ENABLE_UDF) == TRUE
  INF MdeModulePkg/Universal/Disk/UdfDxe/UdfDxe.inf
!endif
!if $(ENABLE_VIRTIO_FS) == TRUE
  INF OvmfPkg/VirtioFsDxe/VirtioFsDxe.inf
!endif

  #
  # Status Code Routing
  #
  INF MdeModulePkg/Universal/ReportStatusCodeRouter/RuntimeDxe/ReportStatusCodeRouterRuntimeDxe.inf

  #
  # Platform Driver
  #
  INF OvmfPkg/VirtioBlkDxe/VirtioBlk.inf
!if $(NETWORK_ENABLE) == TRUE && $(ENABLE_VIRTIO_NET) == TRUE
  INF OvmfPkg/VirtioNetDxe/VirtioNet.inf
!endif
!if $(ENABLE_SCSI) == TRUE
  INF OvmfPkg/VirtioScsiDxe/VirtioScsi.inf
!endif
  INF OvmfPkg/VirtioRngDxe/VirtioRng.inf
  INF OvmfPkg/VirtioSerialDxe/VirtioSerial.inf
!if $(ENABLE_VIRTIO_INPUT) == TRUE
  INF OvmfPkg/VirtioInputDxe/VirtioInput.inf
!endif

!include OvmfPkg/Include/Fdf/ShellDxe.fdf.inc

  #
  # Bds
  #
  INF MdeModulePkg/Universal/DevicePathDxe/DevicePathDxe.inf
  INF MdeModulePkg/Universal/BdsDxe/BdsDxe.inf
!if $(ENABLE_SETUP_UI) == TRUE
  INF MdeModulePkg/Universal/DisplayEngineDxe/DisplayEngineDxe.inf
  INF MdeModulePkg/Universal/SetupBrowserDxe/SetupBrowserDxe.inf
  INF MdeModulePkg/Universal/DriverHealthManagerDxe/DriverHealthManagerDxe.inf
  INF MdeModulePkg/Application/UiApp/UiApp.inf
!endif
  INF MdeModulePkg/Application/BootManagerMenuApp/BootManagerMenuApp.inf
!if $(ENABLE_QEMU_FW_CFG) == TRUE
  INF OvmfPkg/QemuKernelLoaderFsDxe/QemuKernelLoaderFsDxe.inf
!endif

  #
  # Networking stack
  #
!include NetworkPkg/Network.fdf.inc


  #
  # SCSI Bus and Disk Driver
  #
!if $(ENABLE_SCSI) == TRUE
  INF MdeModulePkg/Bus/Scsi/ScsiBusDxe/ScsiBusDxe.inf
  INF MdeModulePkg/Bus/Scsi/ScsiDiskDxe/ScsiDiskDxe.inf
!endif

  #
  # NVME Driver
  #
!if $(ENABLE_NVME) == TRUE
  INF MdeModulePkg/Bus/Pci/NvmExpressDxe/NvmExpressDxe.inf
!endif

  #
  # SMBIOS Support
  #
  INF MdeModulePkg/Universal/SmbiosDxe/SmbiosDxe.inf
  INF OvmfPkg/SmbiosPlatformDxe/SmbiosPlatformDxe.inf

  #
  # ACPI Support
  #
  INF OvmfPkg/PlatformHasAcpiDtDxe/PlatformHasAcpiDtDxe.inf
!if $(ENABLE_ACPI) == TRUE
  INF MdeModulePkg/Universal/Acpi/AcpiTableDxe/AcpiTableDxe.inf
  INF MdeModulePkg/Universal/Acpi/BootGraphicsResourceTableDxe/BootGraphicsResourceTableDxe.inf
!if $(ENABLE_QEMU_FW_CFG) == TRUE
  INF OvmfPkg/AcpiPlatformDxe/AcpiPlatformDxe.inf
!endif
!endif

!if $(ENABLE_CCA) == TRUE
  #
  # Realm Aperture Management
  #
  INF ArmVirtPkg/RealmApertureManagementProtocolDxe/RealmApertureManagementProtocolDxe.inf

  #
  # IoMMU support for Arm CCA
  #
  INF ArmVirtPkg/ArmCcaIoMmuDxe/ArmCcaIoMmuDxe.inf
!elseif $(ENABLE_QEMU_FW_CFG) == TRUE || $(ENABLE_PCI) == TRUE
  INF OvmfPkg/IoMmuAbsentDxe/IoMmuAbsentDxe.inf
!endif

  #
  # PCI support
  #
!if $(ENABLE_PCI) == TRUE
  INF UefiCpuPkg/CpuMmio2Dxe/CpuMmio2Dxe.inf
  INF MdeModulePkg/Bus/Pci/PciHostBridgeDxe/PciHostBridgeDxe.inf
  INF MdeModulePkg/Bus/Pci/PciBusDxe/PciBusDxe.inf
  INF OvmfPkg/PciHotPlugInitDxe/PciHotPlugInit.inf
  INF OvmfPkg/VirtioPciDeviceDxe/VirtioPciDeviceDxe.inf
  INF OvmfPkg/Virtio10Dxe/Virtio10.inf
!endif

  #
  # Video support
  #
!if $(ENABLE_VIDEO) == TRUE
!if $(ENABLE_QEMU_FW_CFG) == TRUE
  INF OvmfPkg/QemuRamfbDxe/QemuRamfbDxe.inf
!endif
!if $(ENABLE_PCI) == TRUE
  INF OvmfPkg/QemuVideoDxe/QemuVideoDxe.inf
!endif
  INF OvmfPkg/VirtioGpuDxe/VirtioGpu.inf
!if $(ENABLE_SETUP_UI) == TRUE
  INF OvmfPkg/PlatformDxe/Platform.inf
!endif
!endif

  #
  # USB Support
  #
!if $(ENABLE_USB) == TRUE
  INF MdeModulePkg/Bus/Pci/UhciDxe/UhciDxe.inf
  INF MdeModulePkg/Bus/Pci/EhciDxe/EhciDxe.inf
  INF MdeModulePkg/Bus/Pci/XhciDxe/XhciDxe.inf
  INF MdeModulePkg/Bus/Usb/UsbBusDxe/UsbBusDxe.inf
  INF MdeModulePkg/Bus/Usb/UsbKbDxe/UsbKbDxe.inf
  INF MdeModulePkg/Bus/Usb/UsbMassStorageDxe/UsbMassStorageDxe.inf
!endif

  #
  # Hash2 Protocol producer
  #
!if $(ENABLE_HASH2) == TRUE
  INF SecurityPkg/Hash2DxeCrypto/Hash2DxeCrypto.inf
!endif

  #
  # TPM2 support
  #
!if $(TPM2_ENABLE) == TRUE
  INF SecurityPkg/Tcg/Tcg2Dxe/Tcg2Dxe.inf
!if $(TPM2_CONFIG_ENABLE) == TRUE
  INF SecurityPkg/Tcg/Tcg2Config/Tcg2ConfigDxe.inf
!endif
!endif

  #
  # TianoCore logo (splash screen)
  #
!if $(ENABLE_VIDEO) == TRUE
  INF MdeModulePkg/Logo/LogoDxe.inf
!endif

  #
  # Ramdisk support
  #
!if $(ENABLE_RAM_DISK) == TRUE
  INF MdeModulePkg/Universal/Disk/RamDiskDxe/RamDiskDxe.inf
!endif
