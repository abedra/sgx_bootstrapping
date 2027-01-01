#pragma once

#include "sgx_urts.h"

#include <iostream>

struct EnclaveResult {
  static sgx_status_t validate(sgx_status_t status, sgx_status_t ecall_status) {
    if (status != SGX_SUCCESS) {
      std::cerr << "SGX status: " << status << std::endl;
      return status;
    }

    if (ecall_status != SGX_SUCCESS) {
      std::cerr << "ECall return value: " << ecall_status << std::endl;
      return ecall_status;
    }

    return SGX_SUCCESS;
  }
};
