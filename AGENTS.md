# sgx_bootstrapping agent guidelines

## Project context

A C++ example of sealing (encrypting and authenticating) data inside an Intel
SGX enclave. `provision` reads an integer from stdin and seals it to
`persistence.seal`; `unseal` recovers and prints it.

- `app/`: untrusted host code (`provision.cpp`, `unseal.cpp`, helper headers)
- `enclave/`: trusted code (`enclave.cpp`), its interface (`enclave.edl`),
  configuration (`enclave.config.xml`) and signing key
- `Makefile`: build definition; `README.md`: setup and usage
- `Dockerfile`: Ubuntu-based Intel SGX SDK toolchain
- `tests/check.sh`: simulation round-trip and failure checks

## Build and checks

Requires the [Intel SGX SDK](https://github.com/intel/confidential-computing.sgx/releases).
Source `/opt/intel/sgxsdk/environment` (or the corresponding path for
your SDK installation). Hardware mode also needs SGX hardware, the Linux
in-kernel SGX driver and Intel's platform software.

- `make`: build in simulation mode (`SGX_MODE=SIM`, the default)
- `make SGX_MODE=HW`: build for a real enclave
- `make clean`: remove build outputs
- `printf '12345\n' | ./provision`, then `./unseal`: manual check, from the root
- `make check`: build and run simulation checks in a temporary directory

CI builds the Docker toolchain, runs simulation checks and builds for hardware.
Use the Docker commands in the README to reproduce the CI checks locally.

## Pitfalls

- `make run` provisions an integer read from stdin, then unseals it.
- Keep EDL buffer sizes and trusted validation consistent. The example seals
  a fixed-size integer, and must validate the ciphertext and associated-data
  lengths before unsealing.
- The enclave compiles with SDK trusted library headers; the app uses C++17.
- The Makefile defaults to `SGX_PRERELEASE=1`; use `SGX_PRERELEASE=0` with
  `SGX_DEBUG=1`.
- `enclave_t.*` and `enclave_u.*` are generated from `enclave.edl` by
  `sgx_edger8r`; edit the EDL, not the generated files.
- `enclave/enclave_private.pem` is a committed signing key used by the build.
  Do not copy its contents elsewhere or use it to sign production enclaves.
- Simulation mode and debug enclaves are for development. Never use the demo
  signing key or disclose production secrets outside an enclave.

## Maintaining agent instructions

This file is the shared repository guidance. Keep tool-specific instruction
files focused on loading or referring to these guidelines so that assistants
receive consistent instructions.

The full set of AI rules files is:

- `AGENTS.md`
- `CLAUDE.md`
- `GEMINI.md`
- `.github/copilot-instructions.md`
- `.amazonq/rules/project.md`
- `.aider.conf.yml`

Whenever asked to add or update AI rules files, cover the full set.
