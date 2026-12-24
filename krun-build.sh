#!/usr/bin/env bash
set -eo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$SCRIPT_DIR"

BUILD_TARGET="${BUILD_TARGET:-RELEASE}"
TOOLCHAIN="${TOOLCHAIN:-GCC}"
JOBS="${JOBS:-$(nproc)}"
REBUILD_TOOLS=0
SECURE_BOOT=0
EXTRA_BUILD_ARGS=()

usage() {
  cat <<EOF
Usage: $(basename "$0") [options] [-- extra build args...]

End-to-end build script for ArmVirtKrun (EDK2 AArch64 firmware for libkrun).

Options:
  -b, --target TARGET   Build target: RELEASE (default), DEBUG, or NOOPT
  -t, --toolchain TAG   EDK2 toolchain tag (default: GCC)
  -j, --jobs N          Parallel build jobs (default: nproc)
  -s, --secure          Enable QEMU_PV_VARS, Secure Boot, and TPM2
  --rebuild-tools       Force rebuilding EDK2 BaseTools
  -h, --help            Show this help message

Environment overrides:
  SOURCE_DATE_EPOCH     Unix timestamp for reproducible builds (default: git HEAD)
  FIRMWARE_VER          PcdFirmwareVersionString (default: edk2-krun-<git-rev>)
  FIRMWARE_VENDOR       PcdFirmwareVendor (default: EDK II (krun <git-rev>))
  FIRMWARE_DATE         PcdFirmwareReleaseDateString, MM/DD/YYYY (default: from SOURCE_DATE_EPOCH)
  FIRMWARE_REVISION     PcdFirmwareRevision UINT32 (default: 0xYYYYMMDD from SOURCE_DATE_EPOCH)
  GCC_AARCH64_PREFIX    Cross-compiler prefix (default: "" on aarch64, aarch64-linux-gnu- otherwise)

Examples:
  $(basename "$0")
  $(basename "$0") --secure
  $(basename "$0") -b DEBUG
  $(basename "$0") -b DEBUG -- -D BUILD_SHELL=TRUE -D FD_SIZE_IN_MB=2
EOF
}

while [[ $# -gt 0 ]]; do
  case "$1" in
    -b|--target)
      BUILD_TARGET="$2"
      shift 2
      ;;
    -t|--toolchain)
      TOOLCHAIN="$2"
      shift 2
      ;;
    -j|--jobs)
      JOBS="$2"
      shift 2
      ;;
    -s|--secure)
      SECURE_BOOT=1
      shift
      ;;
    --rebuild-tools)
      REBUILD_TOOLS=1
      shift
      ;;
    -h|--help)
      usage
      exit 0
      ;;
    --)
      shift
      EXTRA_BUILD_ARGS+=("$@")
      break
      ;;
    *)
      EXTRA_BUILD_ARGS+=("$1")
      shift
      ;;
  esac
done

# Cross-compiler prefix auto-detection
if [[ -z "${GCC_AARCH64_PREFIX+x}" ]]; then
  if [[ "$(uname -m)" == "aarch64" ]]; then
    GCC_AARCH64_PREFIX=""
  else
    GCC_AARCH64_PREFIX="aarch64-linux-gnu-"
  fi
fi
export GCC_AARCH64_PREFIX

# Reproducible timestamp & firmware identification metadata
if [[ -z "${SOURCE_DATE_EPOCH:-}" ]]; then
  SOURCE_DATE_EPOCH="$(git log -1 --format=%ct 2>/dev/null || date +%s)"
fi
export SOURCE_DATE_EPOCH

GIT_REV="$(git describe --tags --always --dirty 2>/dev/null || echo unknown)"
FIRMWARE_VER="${FIRMWARE_VER:-krun-${GIT_REV}}"
FIRMWARE_VENDOR="${FIRMWARE_VENDOR:-EDK II (krun ${GIT_REV})}"
FIRMWARE_DATE="${FIRMWARE_DATE:-$(date -u -d "@${SOURCE_DATE_EPOCH}" +%m/%d/%Y)}"
FIRMWARE_REVISION="${FIRMWARE_REVISION:-$(date -u -d "@${SOURCE_DATE_EPOCH}" +0x%Y%m%d)}"

# Initialize required submodules if missing
REQUIRED_SUBMODULES=(
  BaseTools/Source/C/BrotliCompress/brotli
  CryptoPkg/Library/MbedTlsLib/mbedtls
  CryptoPkg/Library/OpensslLib/openssl
  MdeModulePkg/Library/BrotliCustomDecompressLib/brotli
  MdeModulePkg/Universal/RegularExpressionDxe/oniguruma
  MdePkg/Library/ArmTransferListLib/libtl
  MdePkg/Library/BaseFdtLib/libfdt
  MdePkg/Library/MipiSysTLib/mipisyst
  SecurityPkg/DeviceSecurity/SpdmLib/libspdm
)

MISSING_SUBMODULES=()
for sub in "${REQUIRED_SUBMODULES[@]}"; do
  if [[ ! -d "$sub" ]] || [[ -z "$(ls -A "$sub" 2>/dev/null)" ]]; then
    MISSING_SUBMODULES+=("$sub")
  fi
done

if [[ ${#MISSING_SUBMODULES[@]} -gt 0 ]]; then
  echo "==> Initializing missing submodules: ${MISSING_SUBMODULES[*]}"
  git submodule update --init --depth 1 "${MISSING_SUBMODULES[@]}"
fi

# Build BaseTools if needed
if [[ "$REBUILD_TOOLS" -eq 1 ]] || [[ ! -x BaseTools/Source/C/bin/GenFv ]]; then
  echo "==> Building EDK2 BaseTools (-j${JOBS})"
  make -C BaseTools -j"$JOBS"
fi

# Source EDK2 environment inside a function so edksetup.sh sees no positional args
setup_edk2() {
  # shellcheck disable=SC1091
  source ./edksetup.sh
}
setup_edk2

BUILD_FLAGS=(
  -D KRUN=TRUE
)
if [[ "$SECURE_BOOT" -eq 1 ]]; then
  BUILD_FLAGS+=(
    -D QEMU_PV_VARS=TRUE
    -D SECURE_BOOT_ENABLE=TRUE
    -D TPM2_ENABLE=TRUE
  )
  echo "==> Building ArmVirtKrun (${BUILD_TARGET}, ${TOOLCHAIN}, secure boot + QEMU_PV_VARS + TPM2)"
else
  echo "==> Building ArmVirtKrun (${BUILD_TARGET}, ${TOOLCHAIN})"
fi
echo "    SOURCE_DATE_EPOCH = ${SOURCE_DATE_EPOCH}"
echo "    FIRMWARE_VER      = ${FIRMWARE_VER}"
echo "    FIRMWARE_VENDOR   = ${FIRMWARE_VENDOR}"
echo "    FIRMWARE_DATE     = ${FIRMWARE_DATE}"
echo "    FIRMWARE_REVISION = ${FIRMWARE_REVISION}"

build \
  -a AARCH64 \
  -t "$TOOLCHAIN" \
  -b "$BUILD_TARGET" \
  -p ArmVirtPkg/ArmVirtQemu.dsc \
  -n "$JOBS" \
  "${BUILD_FLAGS[@]}" \
  -D "FIRMWARE_VER=${FIRMWARE_VER}" \
  --pcd "gEfiMdeModulePkgTokenSpaceGuid.PcdFirmwareVendor=L${FIRMWARE_VENDOR}" \
  --pcd "gEfiMdeModulePkgTokenSpaceGuid.PcdFirmwareReleaseDateString=L${FIRMWARE_DATE}" \
  --pcd "gEfiMdeModulePkgTokenSpaceGuid.PcdFirmwareRevision=${FIRMWARE_REVISION}" \
  "${EXTRA_BUILD_ARGS[@]}"

OUTPUT_FD="Build/ArmVirtKrun-AArch64/${BUILD_TARGET}_${TOOLCHAIN}/FV/KRUN_EFI.fd"
echo "==> Done: ${SCRIPT_DIR}/${OUTPUT_FD}"
ls -lh "$OUTPUT_FD"
