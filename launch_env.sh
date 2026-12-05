#!/usr/bin/env bash

export OMP_NUM_THREADS=1
export MKL_NUM_THREADS=1
export NUMEXPR_NUM_THREADS=1
export OPENBLAS_NUM_THREADS=1
export VECLIB_MAXIMUM_THREADS=1

if [ -z "$AGNOS_VERSION" ]; then
  export AGNOS_VERSION="20.8"
fi

export STAGING_ROOT="/data/safe_staging"

# GAC AION UT fork: openpilot's FW query makes the ADAS camera shut down once the harness relay closes
export SKIP_FW_QUERY=1
# the camera connector has no switched power (pin 1 is battery), so the device can boot with the car off and miss the CAN fingerprint
export FINGERPRINT=GAC_AION_UT
