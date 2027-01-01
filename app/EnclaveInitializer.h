#pragma once

#include "sgx_urts.h"

#include <iostream>
#include <string>

struct EnclaveInitializer {
  static sgx_status_t init(sgx_enclave_id_t* eid, const std::string& enclave_name) {
    sgx_status_t status = sgx_create_enclave(enclave_name.c_str(), SGX_DEBUG_FLAG,
                                             nullptr, nullptr, eid, nullptr);
    if (status != SGX_SUCCESS) {
      std::cerr << "SGX error code: " << status << std::endl;
    }
    return status;
  }
};
