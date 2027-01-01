#include "enclave_u.h"
#include "sgx_urts.h"
#include "sgx_tseal.h"
#include "EnclaveInitializer.h"
#include "EnclaveResult.h"
#include "Persistence.h"

#include <array>
#include <iostream>

static int load(sgx_enclave_id_t eid, const Persistence& persistence) {
  alignas(sgx_sealed_data_t) std::array<uint8_t, sizeof(sgx_sealed_data_t) + sizeof(int)> sealed_data{};
  if (persistence.load(sealed_data.data(), sealed_data.size()) != 0) {
    std::cerr << "Could not load " << persistence.path() << std::endl;
    return 1;
  }

  int unsealed = 0;
  sgx_status_t ecall_status = SGX_ERROR_UNEXPECTED;
  sgx_status_t status = unseal(eid, &ecall_status,
                               reinterpret_cast<sgx_sealed_data_t*>(sealed_data.data()),
                               sealed_data.size(),
                               reinterpret_cast<uint8_t*>(&unsealed), sizeof(unsealed));

  if (EnclaveResult::validate(status, ecall_status) != SGX_SUCCESS) {
    std::cerr << "Failed to unseal " << persistence.path() << std::endl;
    return 1;
  }

  std::cout << persistence.path() << " unsealed to: " << unsealed << std::endl;
  return 0;
}

int main() {
  Persistence persistence{std::filesystem::path{"persistence.seal"}};
  if (!persistence.exists()) {
    std::cerr << persistence.path() << " does not exist" << std::endl;
    return 1;
  }

  sgx_enclave_id_t eid = 0;
  if (EnclaveInitializer::init(&eid, "enclave.signed.so") != SGX_SUCCESS) {
    std::cerr << "Failed to initialize enclave." << std::endl;
    return 1;
  }

  const int result = load(eid, persistence);
  sgx_destroy_enclave(eid);
  return result;
}
