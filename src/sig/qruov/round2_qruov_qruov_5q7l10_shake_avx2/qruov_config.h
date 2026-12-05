// SPDX-License-Identifier: MIT
//
// liboqs integration of the QR-UOV Round-2 implementations.
// The package generates qruov_config.h per parameter set at build time
// (qruov_config_h_gen.c with the flags of src/qruov_config.src). In liboqs the
// same QRUOV_* parameters, QRUOV_PLATFORM and QRUOV_PRG_SHAKE are passed as
// compile options by the META files, so this header is intentionally empty.
#pragma once
