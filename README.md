# SGX Bootstrapping Example

This project demonstrates the basics of sealing (encrypting and authenticating) data inside an Intel SGX enclave, storing it on disk, and unsealing it in a separate process.

## Setup

Install the [Intel SGX SDK](https://github.com/intel/confidential-computing.sgx/releases) as described in the [getting started guide](https://aaronbedra.com/post/sgx_getting_started/). The example is tested with SDK 2.31 on Ubuntu 26.04 LTS (x86-64).

Source the SDK environment in your shell before building or executing the example.

```sh
source /opt/intel/sgxsdk/environment
make
```

## Hardware vs Simulation Mode

By default, the example compiles in simulation mode (`SGX_MODE=SIM`). Simulation allows testing the application logic without SGX hardware and provides no hardware-backed security guarantees.

To use a real enclave, you need SGX-capable hardware, the in-kernel Linux SGX driver and the platform software (PSW). Build in hardware mode with:

```sh
make SGX_MODE=HW
```

The build automatically recompiles when switching modes. Provision the integer again on the hardware platform. Sealed data depends on the sealing environment and enclave identity. The committed signing key and debug enclave configuration are for demonstration only.

## Execution

The build produces two programs, `provision` and `unseal`. Run them from the repository root. Provision reads a signed integer from standard input and overwrites `persistence.seal`. The unseal program reads the sealed data from that file.

```sh
printf '12345\n' | ./provision
persistence.seal does not exist, creating
persistence.seal saved with value: 12345
```

```sh
./unseal
persistence.seal unsealed to: 12345
```

The programs return a nonzero status if input, persistence, or enclave operations fail.

In a production system, operate on secrets inside the enclave and return the result of the operation. This example exposes the integer on both sides of the enclave boundary to demonstrate the mechanics of ECALLs and sealing.

## Validation

The simulation check exercises a successful round trip and failure cases for invalid input, missing or malformed files, modified ciphertext, and failed writes.

```sh
make check
```

To run the checks and verify the hardware-mode build without installing the SDK on the host, build the provided Ubuntu-based toolchain image and mount your checkout.

```sh
docker build -t sgx-example .
docker run --rm --user "$(id -u):$(id -g)" \
  --volume "$PWD:/work" --workdir /work sgx-example \
  bash -ec 'source /opt/intel/sgxsdk/environment; make check; make SGX_MODE=HW'
```

The GitHub Actions workflow runs these checks for commits and pull requests. Running in hardware mode requires a suitably configured SGX host.
