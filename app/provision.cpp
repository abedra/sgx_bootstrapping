#include "enclave_u.h"
#include "sgx_urts.h"
#include "sgx_tseal.h"
#include "EnclaveInitializer.h"
#include "EnclaveResult.h"
#include "Persistence.h"

#include <array>
#include <iostream>
#include <sstream>

static int provision(sgx_enclave_id_t eid, const Persistence& persistence, int number) {
  alignas(sgx_sealed_data_t) std::array<uint8_t, sizeof(sgx_sealed_data_t) + sizeof(number)> sealed_data{};
  sgx_status_t ecall_status = SGX_ERROR_UNEXPECTED;
  sgx_status_t status = seal(eid, &ecall_status,
                             reinterpret_cast<uint8_t*>(&number), sizeof(number),
                             reinterpret_cast<sgx_sealed_data_t*>(sealed_data.data()),
                             sealed_data.size());

  if (EnclaveResult::validate(status, ecall_status) != SGX_SUCCESS) {
    std::cerr << "Failed to seal " << persistence.path() << std::endl;
    return 1;
  }

  if (persistence.save(sealed_data.data(), sealed_data.size()) != 0) {
    std::cerr << "Could not save " << persistence.path() << std::endl;
    return 1;
  }

  std::cout << persistence.path() << " saved with value: " << number << std::endl;
  return 0;
}

int main() {
  std::string line;
  std::getline(std::cin, line);
  std::istringstream input(line);
  int number;
  char extra;
  if (!(input >> number) || input >> extra) {
    std::cerr << "Failed to read integer from stdin" << std::endl;
    return 1;
  }

  Persistence persistence{std::filesystem::path{"persistence.seal"}};
  if (!persistence.exists()) {
    std::cout << persistence.path() << " does not exist, creating" << std::endl;
  }

  sgx_enclave_id_t eid = 0;
  if (EnclaveInitializer::init(&eid, "enclave.signed.so") != SGX_SUCCESS) {
    std::cerr << "Failed to initialize enclave." << std::endl;
    return 1;
  }

  const int result = provision(eid, persistence, number);
  sgx_destroy_enclave(eid);
  return result;
}
