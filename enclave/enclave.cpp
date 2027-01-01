#include "sgx_tseal.h"
#include "enclave_t.h"

sgx_status_t seal(uint8_t* plaintext, size_t plaintext_len,
                  sgx_sealed_data_t* sealed_data, size_t sealed_size) {
  if (!plaintext || !sealed_data || plaintext_len != sizeof(int) ||
      sealed_size != sgx_calc_sealed_data_size(0, sizeof(int))) {
    return SGX_ERROR_INVALID_PARAMETER;
  }

  return sgx_seal_data(0, NULL, sizeof(int), plaintext, sealed_size, sealed_data);
}

sgx_status_t unseal(sgx_sealed_data_t* sealed_data, size_t sealed_size,
                    uint8_t* plaintext, uint32_t plaintext_len) {
  if (!plaintext || !sealed_data || plaintext_len != sizeof(int) ||
      sealed_size != sgx_calc_sealed_data_size(0, sizeof(int)) ||
      sgx_get_encrypt_txt_len(sealed_data) != sizeof(int) ||
      sgx_get_add_mac_txt_len(sealed_data) != 0) {
    return SGX_ERROR_INVALID_PARAMETER;
  }

  return sgx_unseal_data(sealed_data, NULL, NULL, plaintext, &plaintext_len);
}
