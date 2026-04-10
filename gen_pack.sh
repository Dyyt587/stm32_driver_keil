#!/usr/bin/env bash
# CMSIS Pack Generator Script for STM32F4xx HAL Driver Pack
# Version: 1.0
# Date: 2026-04-11
# This bash script generates a CMSIS Software Pack using gen-pack library

set -o pipefail

# Set version of gen pack library
REQUIRED_GEN_PACK_LIB="0.8.4"

# Set default command line arguments
DEFAULT_ARGS=(-c "v")

# Pack Output directory (generated .pack file location)
PACK_OUTPUT="./cmsis-pack"

# Temporary pack build directory
PACK_BUILD="./build"

# Specify directory names to be added to pack base directory
PACK_DIRS="
   examples
   doc
 "

# Specify file names to be added to pack base directory (root files)
PACK_BASE_FILES="
   LICENSE
   README.md
   hal_gpio.c
   hal_gpio.h
   hal_uart.c
   hal_uart.h
   hal_timer.c
   hal_timer.h
   stm32f4xx.h
   stm32f407xx.h
   system_stm32f4xx.c
   startup_stm32f407xx.s
   board_init.c
   board_init.h
 "

# Custom preprocess function (optional)
function preprocess() {
  # Create output directory if not exists
  mkdir -p "${PACK_OUTPUT}"
  echo "Preprocessing complete..."
  return 0
}

# Custom postprocess function (optional)  
function postprocess() {
  echo "Postprocessing complete..."
  return 0
}

# Library install function
function install_lib() {
  local URL="https://github.com/Open-CMSIS-Pack/gen-pack/archive/refs/tags/v$1.tar.gz"
  local STATUS=$(curl -sLI "${URL}" | grep "^HTTP" | tail -n 1 | cut -d' ' -f2 || echo "$((600+$?))")
  if [[ $STATUS -ge 400 ]]; then
    echo "Wrong/unavailable gen-pack lib version '$1'!" >&2
    exit 1
  fi
  echo "Downloading gen-pack lib version '$1' to '$2' ..."
  mkdir -p "$2"
  curl -L "${URL}" -s | tar -xzf - --strip-components 1 -C "$2" || exit 1
}

# Load library function
function load_lib() {
  if [[ -d ${GEN_PACK_LIB} ]]; then
    . "${GEN_PACK_LIB}/gen-pack"
    return 0
  fi
  
  local GLOBAL_LIB="/usr/local/share/gen-pack/${REQUIRED_GEN_PACK_LIB}"
  local USER_LIB="${HOME}/.local/share/gen-pack/${REQUIRED_GEN_PACK_LIB}"
  
  if [[ ! -d "${GLOBAL_LIB}" && ! -d "${USER_LIB}" ]]; then
    echo "Required gen_pack lib not found. Installing..." >&2
    install_lib "${REQUIRED_GEN_PACK_LIB}" "${USER_LIB}"
  fi

  if [[ -d "${GLOBAL_LIB}" ]]; then
    . "${GLOBAL_LIB}/gen-pack"
  elif [[ -d "${USER_LIB}" ]]; then
    . "${USER_LIB}/gen-pack"
  else
    echo "Failed to install gen-pack lib!" >&2
    exit 1
  fi
}

# Main execution
load_lib
gen_pack "${DEFAULT_ARGS[@]}" "$@"

exit 0
